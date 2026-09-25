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

typedef struct mem_free_block_s mem_free_block_t;

struct mem_free_block_s {
    size_t size;
    mem_free_block_t* next;
    //canari
};

typedef struct mem_alloc_block_s {
	size_t tailleBlocOccuppe;
}mem_alloc_block_t;

struct allocateur_s{
    //void* first_block;
    mem_fit_function_t *algorithme;
    mem_free_block_t* free_list;
   // void* alloc_list;
};

typedef struct allocateur_s allocateur_t;

allocateur_t *allocateur;       // pointe aussi au debut de lespace quon a 
size_t adr_max_size; 
mem_free_block_t *blocRestant;

//le pointeur vers la zone libre qui se trouve dans le block quon va allouer
// donc le bloc vide qui vient juste après la zone quon vien d'allouer;
mem_free_block_t *ptrFreeBlock;

		mem_free_block_t *ptr = NULL;
		mem_free_block_t *ptrPrecedent ; 

// NOTE : taille du bloc libre cest la taille utilisable avec la taille de la structure ... a changer peut etre après

void mem_init() {
	void *debut_espace = mem_space_get_addr();
	adr_max_size = mem_space_get_size();

    allocateur = (allocateur_t *) debut_espace;          

	mem_free_block_t* first_free_block = (mem_free_block_t *)((char *)debut_espace + sizeof(allocateur_t));
	first_free_block->size = mem_space_get_size() - sizeof(allocateur_t);
	first_free_block->next = NULL;

	//(void *) allocateur -> first_block = debut_espace;
	allocateur -> algorithme = mem_first_fit;
	allocateur -> free_list = first_free_block;
	//allocateur -> alloc_list = (char *)debut_espace + sizeof(allocateur_t);  
	//assert(! "NOT IMPLEMENTED !");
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

//verifie si la taille restante est superier ou non a 8 octets et donc si on la donne a lutilisateur ou pas la peine
int verifierTaille(size_t tailleBlocaAllouer, size_t size){
	size_t tailleRestante =  tailleBlocaAllouer - size;
	size_t tailleEnteteFreeBloc = sizeof(mem_free_block_t) + sizeof(size_t);
	if (tailleRestante <= tailleEnteteFreeBloc)
		return 0;
	else
		return 1;
}

void *mem_alloc(size_t size) {
	//pointeurs necessaire au parcours de la liste des bloc vides
	ptr = allocateur -> free_list;
	ptrPrecedent = ptr;

	if (allocateur -> algorithme == mem_first_fit){
		//recuperer le block vide a allouer
		mem_free_block_t* block = mem_fit_first(allocateur -> free_list ,size );
		if(block == NULL)
			return NULL;

		// on calcule la taille du block free - la taille de la taille = pour avir la taille réele de notre zone a allouer
		size_t tailleBlocaAllouer = block -> size - sizeof(size_t); 

		int x = verifierTaille( tailleBlocaAllouer,  size);
		if(!x){
			size = size +  block -> size;
		}

		//on a block cest le pointeur vers le debut du free block quon veut allouer
		// on declare la nouvelle structure mem alloc block et on lui affecte la valeur de block
		
		mem_alloc_block_t *blocAllouee = (mem_alloc_block_t *) block;
		blocAllouee -> tailleBlocOccuppe = size;                         //bloc allouée aura comme taiolle la taille de la partie a remplir seulmenet sans lentete
		//block maintenant pointe sur le debut du bloc restant après l'allocation
		block = (char)block + sizeof(size_t) + size;

		//verifier si la taille quon va allouer est égale a ce qu est demandé , 
		// cas ou la taille quon veut allouer est egale a la taille du block trouve
		if(tailleBlocaAllouer == size){
			while(ptr != NULL && ptr < blocAllouee){
				ptrPrecedent = ptr;
				ptr = ptr -> next;
			}

			if(ptr == blocAllouee){
				// ptrPrecedent-> next = blocAllouee -> next;  
				ptrPrecedent-> next = ptrFreeBlock; 
			}
			return blocAllouee;
		}
	
		// on aura pas de block restant ça fit juste juste sinon on doit enchainer le block qui restera dans la liste des block frees
		if(tailleBlocaAllouer != size){	
			//verification de si la taille 
			
			if(ttailleBlocaAllouer - size) == sizeof(void *));
			ptr = allocateur -> free_list;
			ptrPrecedent = ptr;
			//blocRestant -> size = tailleBlocaAllouer - size;
			//blocRestant -> next = NULL;
			while(ptr != NULL && ptr < blocAllouee){
				ptrPrecedent = ptr;
				ptr = ptr -> next;
			}

			if(ptr == blocAllouee){
				ptrPrecedent-> next = block; 
				block -> next = ptrFreeBlock; 
			}

		//return (char *)block + sizeof(mem_free_block_t);
		return mem_first_fit(allocateur -> free_list ,size );
	}
		//chainageBlocRestant(blocAllouee);

	if (allocateur -> algorithme == mem_best_fit){
		mem_free_block_t* block = mem_fit_best(allocateur -> free_list ,size );
		if(block == NULL)
			return NULL;
		//return (char *)block + sizeof(mem_free_block_t);
		return mem_best_fit(allocateur -> free_list ,size );
	}
	if (allocateur -> algorithme == mem_worst_fit){
		mem_free_block_t* block = mem_fit_worst(allocateur -> free_list ,size );
		if(block == NULL)
			return NULL;
		//return (char *)block + sizeof(mem_free_block_t);
		return mem_worst_fit(allocateur -> free_list ,size );
	}
	
	//assert(! "NOT IMPLEMENTED !");
    return NULL;

}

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
    
	size_t taille = first_free_block->size - sizeof(void *);
	//while (first_free_block != NULL && first_free_block->size < wanted_size){
	while (first_free_block != NULL && taille < wanted_size){
		first_free_block = first_free_block->next;
	}

	return first_free_block;

	//assert(! "NOT IMPLEMENTED !");
	//return NULL;
}
//-------------------------------------------------------------
mem_free_block_t *mem_best_fit(mem_free_block_t *first_free_block, size_t wanted_size) {
    
	size_t meilleurzone = adr_max_size, difference;
	mem_free_block_t *ptr = NULL;
	size_t taille = first_free_block->size - sizeof(void *);

	while (first_free_block != NULL){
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
	
	//TODO: implement
	
	//assert(! "NOT IMPLEMENTED !");
	//return NULL;
}

//-------------------------------------------------------------
mem_free_block_t *mem_worst_fit(mem_free_block_t *first_free_block, size_t wanted_size) {
    
	size_t pirezone = 0, difference;
	mem_free_block_t *ptr = NULL;
	size_t taille = first_free_block->size - sizeof(void *);

	while (first_free_block != NULL){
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
	
	//TODO: implement
	//assert(! "NOT IMPLEMENTED !");
	//return NULL;
}
