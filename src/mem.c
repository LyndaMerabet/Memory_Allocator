//------------------------------------------------------------------------------
// Projet : TP CSE (malloc)
// Cours  : Conception des systèmes d'exploitation et programmation concurrente
// Cursus : Université Grenoble Alpes - UFRIM²AG - Master 1 - Informatique
//------------------------------------------------------------------------------

#include "mem.h"
#include "mem_space.h"
#include "mem_os.h"
#include <assert.h>

//Definie la structure  bloc libre
struct mem_free_block_s {
    size_t size;
    mem_free_block_t* next;
};

//bloc alloué
struct mem_alloc_block_s{
	size_t tailleBlocOccuppe;
};

typedef struct mem_alloc_block_s mem_alloc_block_t;

//structure de l'en tete  Header
typedef struct allocateur_s{
    mem_fit_function_t *algorithme;
    mem_free_block_t* free_list;
}allocateur_t;

allocateur_t *allocateur;       
size_t adr_max_size; 

//le pointeur vers la zone libre qui se crée dans le block quon va allouer
// donc pointe sur le bloc vide qui vient juste après la zone quon vient d'allouer;
mem_free_block_t *ptrFreeBlock;

//pointeurs pour parcour de liste chainée
mem_free_block_t *ptr;
mem_free_block_t *ptrPrecedent =NULL;

//pointeur sur le début de la méoire qu'on peut allouer/libérer (zone apres le header)
void *debut_espace; 

//pointeur sur la fin de la méoire qu'on peut allouer/libérer (zone apres le header)
void *fin_espace;
//-------------------------------------------------------------
// mem_init
//-------------------------------------------------------------
/**
 * Initialize the memory allocator.
 * If already init it will re-init.
**/


void mem_init() {
	debut_espace = mem_space_get_addr();
	fin_espace= (char *)mem_space_get_addr() + mem_space_get_size();
	adr_max_size = mem_space_get_size();

    allocateur = (allocateur_t *) debut_espace; 
	debut_espace = (char *)debut_espace + sizeof(allocateur_t);

	mem_free_block_t* first_free_block = (mem_free_block_t *)(char *)debut_espace ;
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

//verifie si la taille restante est superier ou non a 8 octets et donc si on la donne a lutilisateur ou pas 
int verifierTaille(size_t tailleBlocaAllouer, size_t size){
	size_t tailleRestante =  tailleBlocaAllouer - size;
	if (tailleRestante < sizeof(mem_free_block_t) )
		return 0;
	else
		return 1;
}

mem_alloc_block_t* mem_init_blocAllouer(mem_free_block_t *block, size_t size  ){
		ptr = allocateur -> free_list;
		ptrPrecedent = ptr;

	// on calcule la taille du block free - la taille de la taille = pour avir la taille réele de notre zone a allouer
		size_t tailleBlocaAllouer = block -> size - sizeof(size_t); 
		mem_alloc_block_t *blocAllouee = (mem_alloc_block_t *) block;
		ptrFreeBlock = block -> next;

		int x = verifierTaille(tailleBlocaAllouer,  size);
		
		//taille restante insuffisante pour un bloc vide => on la rajoute a lutilisateur
		if(!x){
			blocAllouee -> tailleBlocOccuppe = tailleBlocaAllouer;                       //bloc allouée aura comme taille la taille de la partie a remplir seulmenet sans lentete
			if((mem_alloc_block_t *)ptr == blocAllouee){     //si le block cest le premier
				allocateur -> free_list = ptrFreeBlock;
			}else{        
				while((mem_alloc_block_t *)ptr < blocAllouee){
					ptrPrecedent = ptr;
					ptr = ptr -> next;
				}
				ptrPrecedent-> next = ptrFreeBlock;  
			}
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
	return blocAllouee + 1; //renvoyer ladresse juste apres len tete a lutilisateur sinon il ecrira sur lentete
} 

size_t totalEspaceRestant(){
	ptr = allocateur -> free_list;
	size_t total=0;
	while(ptr != NULL){
		total += ptr -> size;
		ptr = ptr -> next;
	}
	return total;
}

void *mem_alloc(size_t size) {

	if (size == 0)
        return NULL;

	//Alignement ; si la taille nest pas multiple de 8 on aura le reste de la dicions != 0
	//et il nous manque ce 8-ce reste pour avoir un multiple de 8
    if (size % 8 != 0){
        size = size + ( 8 - (size % 8));
	}

	if (totalEspaceRestant() < (size + sizeof(mem_alloc_block_t)))
		return NULL;

	mem_free_block_t* block = NULL ;

	if (allocateur -> algorithme == mem_first_fit)
		block = mem_first_fit(allocateur -> free_list ,size );
	else if (allocateur -> algorithme == mem_best_fit)
	    block = mem_best_fit(allocateur -> free_list ,size );
	else if (allocateur -> algorithme == mem_worst_fit)
		block = mem_worst_fit(allocateur -> free_list ,size );

	if(block == NULL)
		return NULL;

	return mem_init_blocAllouer(block, size);
}

//-------------------------------------------------------------
// mem_get_size
//-------------------------------------------------------------
size_t mem_get_size(void * zone){
	if(zone != NULL)
	//pointeur de lutilisateur pointe sur le debut de la zone donc revenons en arriere pour lentete
		return ((mem_alloc_block_t *)zone - 1) -> tailleBlocOccuppe;
    else
		return 0;
}

//-------------------------------------------------------------
// mem_free
//-------------------------------------------------------------
/**
 * Free an allocated bloc.
**/
void mem_free(void *zone) {
	
	if(zone == NULL || zone <  debut_espace || zone >= fin_espace)
		return;

	//zone cest ladresse de lutilisateur donc ne commence as de l'entet d'ou la soustraction
	mem_free_block_t *blocALiberer = (mem_free_block_t *) ((char *)zone - sizeof(mem_alloc_block_t));
	blocALiberer -> size = ((mem_alloc_block_t*)blocALiberer) ->tailleBlocOccuppe + sizeof(mem_alloc_block_t);

	ptr = allocateur -> free_list;
	ptrPrecedent = NULL;

	while(ptr != NULL && ptr < blocALiberer){
		ptrPrecedent = ptr;
		ptr = ptr->next;
	}

	blocALiberer -> next = ptr;
	if(ptrPrecedent == NULL){
		allocateur -> free_list = blocALiberer;		
	}else{
		ptrPrecedent -> next = blocALiberer;		
	}

	if(ptrPrecedent != NULL &&(char*)ptrPrecedent + ptrPrecedent->size == (char *)blocALiberer){
		
			ptrPrecedent -> size += blocALiberer -> size;
			ptrPrecedent -> next = blocALiberer -> next;
			blocALiberer = ptrPrecedent;
		
	}

		//dans le cas ou on librer le bloc avant le premier bloc vide de lamemoire
		// ptr precedent et ptr dans ce cas poiterons vers la meme donnée mais blocALiberer aussi et donc ligne de blocALiberer -> next ecrase la premier
	if(ptr !=NULL && (char *)blocALiberer + blocALiberer->size == (char *)ptr){
		blocALiberer -> size += ptr -> size; 
		blocALiberer -> next =  ptr -> next;
	} 
}

//-------------------------------------------------------------
// Itérateur(parcours) sur le contenu de l'allocateur
// mem_show
//-------------------------------------------------------------
void mem_show(void (*print)(void *, size_t, int free)) {
	mem_free_block_t *libre = allocateur->free_list;
	void *ptrBloc = debut_espace;
	size_t tailleTotale=0, tailleBloc;
	size_t adrMax = adr_max_size - sizeof(allocateur_t); 

	while(tailleTotale < adrMax){
		if(ptrBloc == (void *)libre){
			//bloc free => taille du block size comprend lentete
			tailleBloc = libre-> size;
			libre= libre-> next;
			print(ptrBloc,tailleBloc ,1);
		}else{
			//bloc alloue => taille du block ne comprend pas lentete
			tailleBloc = sizeof(mem_alloc_block_t) + ((mem_alloc_block_t *)ptrBloc)->tailleBlocOccuppe ;
			print(ptrBloc, tailleBloc,0);
		}
		tailleTotale += tailleBloc;
		ptrBloc = (char *)ptrBloc + tailleBloc;
	}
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
		taille = first_free_block->size - sizeof(mem_alloc_block_t);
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
		taille = first_free_block->size - sizeof(mem_alloc_block_t);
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
		taille = first_free_block->size - sizeof(mem_alloc_block_t);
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
