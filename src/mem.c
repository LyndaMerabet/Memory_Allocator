//------------------------------------------------------------------------------
// Projet : TP CSE (malloc)
// Cours  : Conception des systèmes d'exploitation et programmation concurrente
// Cursus : Université Grenoble Alpes - UFRIM²AG - Master 1 - Informatique
//------------------------------------------------------------------------------

#include "mem.h"
#include "mem_space.h"
#include "mem_os.h"
#include <assert.h>

//-------------------------------------------------------------
// mem_init
//-------------------------------------------------------------
/**
 * Initialize the memory allocator.
 * If already init it will re-init.
**/

//Definie la structure  bloc libre


struct mem_free_block_s {
    size_t size;
    mem_free_block_t* next;
};

typedef struct mem_alloc_block_s {
	size_t tailleBlocOccuppe;
}mem_alloc_block_t;

struct allocateur_s{
    mem_fit_function_t *algorithme;
    mem_free_block_t* free_list;
};

typedef struct allocateur_s allocateur_t;

allocateur_t *allocateur;       // pointe aussi au debut de lespace quon a 
size_t adr_max_size; 

//le pointeur vers la zone libre qui se crée dans le block quon va allouer
// donc pointe sur le bloc vide qui vient juste après la zone quon vient d'allouer;
mem_free_block_t *ptrFreeBlock;

//pointeurs pour parcour de liste chainée
mem_free_block_t *ptr;
mem_free_block_t *ptrPrecedent =NULL;

void mem_init() {
	void *debut_espace = mem_space_get_addr();
	adr_max_size = mem_space_get_size();

    allocateur = (allocateur_t *) debut_espace;          

	mem_free_block_t* first_free_block = (mem_free_block_t *)((char *)debut_espace + sizeof(allocateur_t));
	first_free_block->size = mem_space_get_size() - sizeof(allocateur_t);
	first_free_block->next = NULL;

	allocateur -> algorithme = mem_first_fit;
	allocateur -> free_list = first_free_block;
}

//-------------------------------------------------------------
// mem_alloc
//-------------------------------------------------------------
/**
 * Allocate a bloc of the given size.
**/

// void chainageBlocRestant(mem_free_block_t *block){



// 			while(ptr != NULL && ptr<block ){
// 				ptrPrecedent = ptr;
// 				ptr = ptr->next;
// 			}
// 			if(ptr == block){
// 				block -> next = ptrPrecedent->next;
// 				ptrPrecedent->next = block;
// 			}else{
// 				if(ptr!=NULL){
// 					allocateur -> free_list = block;
// 					block = ptr;
// 				}else{

// 				}
// }

//verifie si la taille restante est superier ou non a 8 octets et donc si on la donne a lutilisateur ou pas 
int verifierTaille(size_t tailleBlocaAllouer, size_t size){
	size_t tailleRestante =  tailleBlocaAllouer - size;
	if (tailleRestante <= sizeof(mem_free_block_t *) )
		return 0;
	else
		return 1;
}

void *mem_alloc(size_t size) {
	ptr = allocateur -> free_list;
	ptrPrecedent = ptr;

	if(ptr == NULL)
		return NULL;

	if (allocateur -> algorithme == mem_first_fit){
		mem_free_block_t* block = mem_first_fit(allocateur -> free_list ,size );
		if(block == NULL)
			return NULL;

		// on calcule la taille du block free - la taille de la taille = pour avir la taille réele de notre zone a allouer
		size_t tailleBlocaAllouer = block -> size - sizeof(size_t); 
		mem_alloc_block_t *blocAllouee = (mem_alloc_block_t *) block;

		int x = verifierTaille(tailleBlocaAllouer,  size);
		
		//taille restante insuffisante pour un bloc vide => on la rajoute a lutilisateur
		if(!x){
			allocateur -> free_list = block -> next;
			blocAllouee -> tailleBlocOccuppe = tailleBlocaAllouer;                       //bloc allouée aura comme taille la taille de la partie a remplir seulmenet sans lentete
		}else{
			blocAllouee -> tailleBlocOccuppe = size;  

			ptrFreeBlock = block -> next;
			block = (mem_free_block_t *)((char *)block + sizeof(size_t) + size);
			block->size = tailleBlocaAllouer - size;
			block -> next = ptrFreeBlock;
			allocateur -> free_list = block;
		}
		return (void *)(blocAllouee + 1);
	}
	
	if (allocateur -> algorithme == mem_best_fit){
		mem_free_block_t* block = mem_best_fit(allocateur -> free_list ,size );
		if(block == NULL)
			return NULL;

		ptrFreeBlock = block -> next;
		size_t tailleBlocaAllouer = block -> size - sizeof(size_t); 
		mem_alloc_block_t *blocAllouee = (mem_alloc_block_t *) block;

		int x = verifierTaille( tailleBlocaAllouer,  size);

		//cas ou y a pas de nouveau block libre
		if(!x){
			blocAllouee -> tailleBlocOccuppe = tailleBlocaAllouer;
			
			if((mem_alloc_block_t *)ptr == blocAllouee){     //si le block cest le premier
				allocateur -> free_list = ptrFreeBlock;
			}else{        
				while((mem_alloc_block_t *)ptr < blocAllouee){
					ptrPrecedent = ptr;
					ptr = ptr -> next;
				}
				ptrPrecedent-> next = ptrFreeBlock;  
			}
		//cas ou y a un nv bloc libre
		}else{
			blocAllouee -> tailleBlocOccuppe = size;  

			block = (mem_free_block_t *)((char *)block + sizeof(size_t) + size);
			block->size = tailleBlocaAllouer - size;
			block -> next = ptrFreeBlock;
			if((mem_alloc_block_t *)ptr == blocAllouee)
				allocateur -> free_list = block;
			else{
				while((mem_alloc_block_t *)ptr < blocAllouee){
					ptrPrecedent = ptr;
					ptr = ptr -> next;
				}
				ptrPrecedent-> next = block ;  
			}
		}
		return (void *)(blocAllouee + 1);
	}

	if (allocateur -> algorithme == mem_worst_fit){
		mem_free_block_t* block = mem_worst_fit(allocateur -> free_list ,size );
		if(block == NULL)
			return NULL;

		ptrFreeBlock = block -> next;
		size_t tailleBlocaAllouer = block -> size - sizeof(size_t); 
		mem_alloc_block_t *blocAllouee = (mem_alloc_block_t *) block;

		int x = verifierTaille( tailleBlocaAllouer,  size);

		//cas ou y a pas de nouveau block libre
		if(!x){
			blocAllouee -> tailleBlocOccuppe = tailleBlocaAllouer;
			
			if((mem_alloc_block_t *)ptr == blocAllouee){     //si le block cest le premier
				allocateur -> free_list = ptrFreeBlock;
			}else{        
				while((mem_alloc_block_t *)ptr < blocAllouee){
					ptrPrecedent = ptr;
					ptr = ptr -> next;
				}
				ptrPrecedent-> next = ptrFreeBlock;  
			}
		//cas ou y a un nv bloc libre
		}else{
			blocAllouee -> tailleBlocOccuppe = size;  

			block = (mem_free_block_t *)((char *)block + sizeof(size_t) + size);
			block->size = tailleBlocaAllouer - size;
			block -> next = ptrFreeBlock;
			if((mem_alloc_block_t *)ptr == blocAllouee)
				allocateur -> free_list = block;
			else{
				while((mem_alloc_block_t *)ptr < blocAllouee){
					ptrPrecedent = ptr;
					ptr = ptr -> next;
				}
				ptrPrecedent-> next = block ;  
			}
		}
		return (void *)(blocAllouee + 1);
	}
	return NULL;
}



//-------------------------------------------------------------
// mem_get_size
//-------------------------------------------------------------
size_t mem_get_size(void * zone){
    //TODO: implement
	assert(! "NOT IMPLEMENTED !");
    return 0;
}

//-------------------------------------------------------------
// mem_free
//-------------------------------------------------------------
/**
 * Free an allocaetd bloc.
**/
void mem_free(void *zone) {
    //TODO: implement
	assert(! "NOT IMPLEMENTED !");
}

//-------------------------------------------------------------
// Itérateur(parcours) sur le contenu de l'allocateur
// mem_show
//-------------------------------------------------------------
void mem_show(void (*print)(void *, size_t, int free)) {
	
	//debut_espace = (char *)debut_espace + sizeof(allocateur_t);
	
	//structure dbeut_espace->
	
	
	assert(! "NOT IMPLEMENTED !");
}

//-------------------------------------------------------------
// mem_fit
//-------------------------------------------------------------
void mem_set_fit_handler(mem_fit_function_t *mff) {
	allocateur -> algorithme = mff;
	//assert(! "NOT IMPLEMENTED !");
}

//-------------------------------------------------------------
// Stratégies d'allocation
//-------------------------------------------------------------
mem_free_block_t *mem_first_fit(mem_free_block_t *first_free_block, size_t wanted_size) {
    
	size_t taille;
	while (first_free_block != NULL) {
		taille = first_free_block->size - sizeof(void *);
		if (taille >= wanted_size)
			break;             
		first_free_block = first_free_block->next;
	}
	return first_free_block;

}
//-------------------------------------------------------------
mem_free_block_t *mem_best_fit(mem_free_block_t *first_free_block, size_t wanted_size) {
    
	size_t meilleurzone = adr_max_size, difference;
	mem_free_block_t *ptr = NULL;
	size_t taille;

	while (first_free_block != NULL){
		taille = first_free_block->size - sizeof(void *);
		if(taille < wanted_size){
			first_free_block = first_free_block->next;
		}else{
			difference = taille - wanted_size;
			if(meilleurzone > difference){
				meilleurzone = difference;
				ptr = first_free_block;
			}
			first_free_block = first_free_block->next;
		}
	}
	return ptr;
}

//-------------------------------------------------------------
mem_free_block_t *mem_worst_fit(mem_free_block_t *first_free_block, size_t wanted_size) {
    
	size_t pirezone = 0, difference;
	mem_free_block_t *ptr = NULL;
	size_t taille;

	while (first_free_block != NULL){
		taille = first_free_block->size - sizeof(void *);
		if(taille < wanted_size){
			first_free_block = first_free_block->next;			
		}else{
			difference = taille - wanted_size;
			if(pirezone <= difference){
				pirezone = difference;
				ptr = first_free_block;
			}
			first_free_block = first_free_block->next;
		}
	}
	return ptr;
}
