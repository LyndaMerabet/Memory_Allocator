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

struct allocateur_s{
    //void* first_block;
    mem_fit_function_t *algorithme;
    mem_free_block_t* free_list;
   // void* alloc_list;
};

typedef struct allocateur_s allocateur_t;

allocateur_t *allocateur;       // pointe aussi au debut de lespace quon a 
size_t adr_max_size; 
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
void *mem_alloc(size_t size) {
	if (allocateur -> algorithme == mem_first_fit){
		//mem_free_block_t* block = mem_fit_first(allocateur -> free_list ,size );
		//return (char *)block + sizeof(mem_free_block_t);
		return mem_first_fit(allocateur -> free_list ,size );
	}
	if (allocateur -> algorithme == mem_best_fit){
		//mem_free_block_t* block = mem_fit_best(allocateur -> free_list ,size );
		//return (char *)block + sizeof(mem_free_block_t);
		return mem_best_fit(allocateur -> free_list ,size );
	}
	if (allocateur -> algorithme == mem_worst_fit){
		//mem_free_block_t* block = mem_fit_worst(allocateur -> free_list ,size );
		//return (char *)block + sizeof(mem_free_block_t);
		return mem_worst_fit(allocateur -> free_list ,size );
	}
	
	//assert(! "NOT IMPLEMENTED !");
    return NULL;
}



//-------------------------------------------------------------
// mem_get_size
//-------------------------------------------------------------
size_t mem_get_size(void * zone)
{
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
    
	while (first_free_block != NULL && first_free_block->size < wanted_size){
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

	while (first_free_block != NULL){
		if(first_free_block->size < wanted_size){
			first_free_block = first_free_block->next;
			continue;
		}

		difference = first_free_block->size - wanted_size;
		if(meilleurzone > difference){
			meilleurzone = difference;
			ptr = first_free_block;
		}
		first_free_block = first_free_block->next;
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

	while (first_free_block != NULL){
		if(first_free_block->size < wanted_size){
			first_free_block = first_free_block->next;
			continue;
		}

		difference = first_free_block->size - wanted_size;
		if(pirezone < difference){
			pirezone = difference;
			ptr = first_free_block;
		}
		first_free_block = first_free_block->next;
	}
	return ptr;
	
	//TODO: implement
	//assert(! "NOT IMPLEMENTED !");
	//return NULL;
}
