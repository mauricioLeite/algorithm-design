#include "BTree.h"
#include <iostream>

void Initialize(Dict &dict){
    dict = nullptr;
}

void Search(Register* reg, Dict &dict) {
    if(dict == nullptr){
        printf("Error: Register %d not present in the tree.\n", reg->key);
        reg->key = 0;
        return;
    }
    int i = 0;
    while((i < dict->n - 1) && reg->key > dict->registers[i].key) i++;
    if(i <= dict->n && reg->key == dict->registers[i].key){
        *reg = dict->registers[i];
        return;
    }
    else if(reg->key < dict->registers[i].key) Search(reg, dict->pages[i]);
    else Search(reg, dict->pages[i+1]);
}

// Insert helper functions
namespace {

    void InsertInPage(Dict dict, Register reg, PagePtr rightPage){
        int k = dict->n - 1;
        while (k >= 0 && reg.key < dict->registers[k].key) {
            dict->registers[k+1] = dict->registers[k];
            dict->pages[k+2] = dict->pages[k+1];
            k--;
        }
        dict->registers[k+1] = reg;
        dict->pages[k+2] = rightPage;
        dict->n++;
    }

    void InsertOperation(Register reg, Dict dict, int *grew, Register *reg_return, PagePtr *page_return){
        if(dict == nullptr) {
            *grew = 1;
            *reg_return = reg;
            *page_return = nullptr;
            return;
        }
        int i = 0;
        while((i < dict->n - 1) && reg.key > dict->registers[i].key) i++;
        if(reg.key == dict->registers[i].key){
            printf("Error: Duplicate key insertion attempted.\n");
            *grew = 0;
            *page_return = dict;
            return;
        }
        // Adjust the correct page to walk down
        if(reg.key > dict->registers[i].key) i++;
        InsertOperation(reg, dict->pages[i], grew, reg_return, page_return);
        
        if(!*grew) {
            *page_return = dict;
            return;
        }
    
        // Page has space to insert the new key
        if(dict->n < MAX_REGS){
            InsertInPage(dict, *reg_return, *page_return);
            *grew = 0;
            *page_return = dict;
            return;
        }
    
        // Page is full, need to split
        PagePtr new_page = (PagePtr) malloc (sizeof(Page));
        new_page->n = 0;
        new_page->pages[0] = nullptr;
        if(i <= MIN_REGS){
            // Move the last element to the new page and insert in the current page
            InsertInPage(new_page, dict->registers[MAX_REGS-1], dict->pages[MAX_REGS]);
            dict->n--;
            InsertInPage(dict, *reg_return, *page_return);
        } else {
            // Insert in the new page
            InsertInPage(new_page, *reg_return, *page_return);
        }
    
        for(int j = MIN_REGS + 1; j < MAX_REGS; j++) {
            InsertInPage(new_page, dict->registers[j], dict->pages[j+1]);
            dict->pages[j+1] = nullptr;
        }
        dict->n = MIN_REGS;
        new_page->pages[0] = dict->pages[MIN_REGS + 1];
        *reg_return = dict->registers[MIN_REGS];
        *page_return = new_page;
    }

}

void Insert(Register reg, Dict &dict) {
    int grew;
    Register reg_return;
    PagePtr page_return;
    PagePtr aux;

    InsertOperation(reg, dict, &grew, &reg_return, &page_return);
    // Tree grew in height, need to create a new root
    if(grew) {
        aux = (PagePtr) malloc(sizeof(Page));
        aux->n = 1;
        aux->registers[0] = reg_return;
        aux->pages[0] = dict;
        aux->pages[1] = page_return;
        dict = aux;
    }
}

// Remove helper functions
namespace {

    void Reconstitute(PagePtr dict, PagePtr parent, int parent_pos, int *shrink) {
        PagePtr aux;
        int extra_regs;
        if(parent_pos < parent->n) {
            // Aux is the right sibling
            aux = parent->pages[parent_pos+1];
            extra_regs = (aux->n - MIN_REGS + 1) / 2;
            dict->registers[dict->n] = parent->registers[parent_pos];
            dict->pages[dict->n + 1] = aux->pages[0];
            dict->n++;
            if(extra_regs > 0) {
                // Have space to redistribute from the right sibling
                for(int j = 1; j < extra_regs; j++) 
                    InsertInPage(dict, aux->registers[j-1], aux->pages[j]);
                parent->registers[parent_pos] = aux->registers[extra_regs - 1];
                aux->n -= extra_regs;
                for(int j = 0; j < aux->n; j++)
                    aux->registers[j] = aux->registers[j + extra_regs];
                for(int j = 0; j <= aux->n; j++)
                    aux->pages[j] = aux->pages[j + extra_regs];
                *shrink = 0;
            } else {
                // Merge the pages and decrease the parent
                for(int j = 1; j <= MIN_REGS; j++)
                    InsertInPage(dict, aux->registers[j-1], aux->pages[j]);
                free(aux);
                for(int j = parent_pos; j < parent->n; j++) {
                    parent->registers[j-1] = parent->registers[j];
                    parent->pages[j] = parent->pages[j + 1];
                }
                parent->n--;
                if(parent->n >= MIN_REGS) *shrink = 0;
            }
        } else {
            // Aux is the left sibling
            aux = parent->pages[parent_pos - 1];
            extra_regs = (aux->n - MIN_REGS + 1) / 2;
            for(int j = dict->n; j>=1; j--)
                dict->registers[j] = dict->registers[j-1];
            dict->registers[0] = parent->registers[parent_pos - 1];
            for(int j = dict->n; j>=0; j--)
                dict->pages[j + 1] = dict->pages[j];
            dict->n++;
            if(extra_regs > 0) {
                // Have space to redistribute from the left sibling
                for(int j = 1; j < extra_regs; j++) 
                    InsertInPage(dict, aux->registers[aux->n - j], aux->pages[aux->n - j + 1]);
                dict->pages[0] = aux->pages[aux->n - extra_regs + 1];
                parent->registers[parent_pos - 1] = aux->registers[aux->n - extra_regs];
                aux->n -= extra_regs;
                *shrink = 0;
            } else {
                // Merge the pages and decrease the parent
                for(int j = 1; j <= MIN_REGS; j++)
                    InsertInPage(aux, dict->registers[j-1], dict->pages[j]);
                free(dict);
                parent->n--;
                if(parent->n >= MIN_REGS) *shrink = 0;
            }

        }
    }

    void Antecessor(PagePtr dict, int pos, PagePtr parent, int *shrink) {
        if(parent->pages[parent->n] != nullptr) {
            Antecessor(dict, pos, parent->pages[parent->n], shrink);
            if(*shrink) Reconstitute(parent->pages[parent->n], parent, parent->n, shrink);
            return;
        }
        dict->registers[pos-1] = parent->registers[parent->n-1];
        parent->n--;
        *shrink = (parent->n < MIN_REGS);
    }

    void RemoveOperation(TypeKey key, PagePtr dict, int *shrink) {
        if(dict == nullptr) {
            printf("Error: Key %d not found.\n", key);
            *shrink = 0;
            return;
        }

        int index = 1;
        while(index < dict->n && key > dict->registers[index-1].key) index++;
        if(key == dict->registers[index-1].key) {
            if(dict->pages[index-1] == nullptr) {
                // Leaf page
                dict->n--;
                *shrink = (dict->n < MIN_REGS);
                for(int j = index; j <= dict->n; j++) {
                    dict->registers[j-1] = dict->registers[j];
                    dict->pages[j] = dict->pages[j + 1];
                }
                return;
            }
            Antecessor(dict, index, dict->pages[index-1], shrink);
            if(*shrink) Reconstitute(dict->pages[index-1], dict, index - 1, shrink);
            return;
        }
        if(key > dict->registers[index-1].key) index++;
        RemoveOperation(key, dict->pages[index-1], shrink);
        if(*shrink) Reconstitute(dict->pages[index-1], dict, index - 1, shrink);
        
    }

}

void Remove(TypeKey key, Dict &dict) {
    int shrink;

    RemoveOperation(key, dict, &shrink);
    if(shrink && dict->n == 0) {
        // Tree height decreased by one and root page is empty
        PagePtr aux = dict;
        dict = dict->pages[0];
        free(aux);
    }

}

void PrintPage(PagePtr dict, int level, int page_num) {
    if(dict == nullptr) return;
    printf("Level %d - Page %d - Number of keys: %d\n", level, page_num, dict->n);
    printf("Keys: [");
    for(int i = 0; i < dict->n; i++) {
        printf(" %d", dict->registers[i].key);
        if(i < dict->n - 1) printf(",");
    }
    printf(" ]\n");
    for(int i = 0; i <= dict->n; i++) {
        PrintPage(dict->pages[i], level + 1, i);
    }
}

void PrintDict(Dict &dict) {
    PrintPage(dict, 0, 0);
}