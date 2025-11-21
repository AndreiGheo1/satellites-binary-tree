/* GHEORGHITA Andrei - grupa 313CA */

/* Pentru aceasta tema am folosit
laboratorul 7 pentru a-mi construi
min-heap-ul. */

/**
 * SDA 2025
 * Lab 07 - BST & Heap
 * Heap implementation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define DIE(assertion, call_description)         \
    do {                                         \
        if (assertion) {                         \
            fprintf(stderr, "(%s, %d): ",        \
                    __FILE__, __LINE__);         \
            perror(call_description);            \
            exit(EXIT_FAILURE);                  \
        }                                        \
    } while (0)

/* Get the index of the parent */
#define GO_UP(x) (((x) - 1) / 2)

/* Get the index of the left child */
#define GO_LEFT(x) (2 * (x) + 1)

/* Get the index of the right child */
#define GO_RIGHT(x) (2 * (x) + 2)

/* Am folosit elementele din heap ca noduri
pentru o parcurgere mai usoara a elementelor. */

typedef struct satellite_node_t satellite_node_t;
struct satellite_node_t{
	char *name;
	int frequency;
	satellite_node_t *left;
	satellite_node_t *right;
};

typedef struct {
	/* heap elements */
	void *arr;

	int size;
	int capacity;
	/* The size of the data stored in the heap */
	size_t data_size;
	/* function used for sorting the keys */
	int (*cmp)(const void *key1, const void *key2);
} min_heap_t;

/* Functie in care compar frecventa si numele a doi sateliti.
daca frecventele satelitilor sunt diferite, atunci compar
satelitii in functie de frecventele lor, dar daca sunt egale,
ii compar in functie ordinea lor alfabetica. */

int compare_satellites(const void *key1, const void *key2) {
    satellite_node_t *satellite1 = *(satellite_node_t **)key1;
    satellite_node_t *satellite2 = *(satellite_node_t **)key2;

    if (satellite1->frequency != satellite2->frequency) {
        return satellite1->frequency - satellite2->frequency;
    }
    return strcmp(satellite1->name, satellite2->name);
}

min_heap_t *min_heap_create(size_t data_size, int nr_of_elems)
{
	min_heap_t *heap;

	heap = (min_heap_t *)malloc(sizeof(* heap));
	DIE(heap == NULL, "heap malloc");
	heap->arr = malloc(nr_of_elems * data_size);
	heap->capacity = nr_of_elems;
	heap->size = 0;
	heap->data_size = data_size;
	heap->cmp = compare_satellites;
	
	return heap;
}

/**
 * Make sure the constraints in the heap are fulfilled at all times during
 * the insertion process. (arr[GO_UP(x)] > arr[x])
 */
static void __min_heap_insert_fix(min_heap_t *heap, int pos) {
    satellite_node_t **arr = (satellite_node_t **)heap->arr;
    satellite_node_t *temp = arr[pos];
    int parent;

    while (pos > 0) {
        parent = GO_UP(pos);
        if (heap->cmp(&temp, &arr[parent]) < 0) {
            arr[pos] = arr[parent];
            pos = parent;
        } else {
            break;
        }
    }
    
    arr[pos] = temp;
}

/**
 * @brief Insert a new element in a heap
 *
 * @param heap The heap where to insert the new element
 * @param data The data to be inserted in heap
 */
void min_heap_insert(min_heap_t *heap, void *data) {
    satellite_node_t **arr = (satellite_node_t **)heap->arr;
    arr[heap->size] = *(satellite_node_t **)data;
    __min_heap_insert_fix(heap, heap->size);
    heap->size++;

    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->arr = realloc(heap->arr, heap->capacity * heap->data_size);
        DIE(heap->arr == NULL, "realloc heap->arr");
    }
}

void *min_heap_top(min_heap_t *heap)
{
	/* TODO */
	satellite_node_t **arr = (satellite_node_t **)heap->arr;
    return arr[0];
}

/**
 * Rebalance and/or reorder if needed.
 */
static void __min_heap_pop_fix(min_heap_t *heap, int pos) {
    satellite_node_t **arr = (satellite_node_t **)heap->arr;
    satellite_node_t *temp = arr[pos];
    int child;

    while (GO_LEFT(pos) < heap->size) {
        child = GO_LEFT(pos);

        if (child + 1 < heap->size && heap->cmp(&arr[child + 1], &arr[child]) < 0)
            child++;

        if (heap->cmp(&temp, &arr[child]) <= 0)
            break;

        arr[pos] = arr[child];
        pos = child;
    }

    arr[pos] = temp;
}

/**
 * @brief Remove the top element
 *
 * @param heap The heap to remove the top element from
 */
void min_heap_pop(min_heap_t *heap) {
    satellite_node_t **arr = (satellite_node_t **)heap->arr;
    arr[0] = arr[heap->size - 1];
    heap->size--;
    __min_heap_pop_fix(heap, 0);
}

void min_heap_free(min_heap_t *heap)
{
	/* TODO */
	free(heap->arr);
	free(heap);
}

/* Functie pentru a crea arborele de sateliti,
luand elementul din varful min-heap-ului, ce
reprezinta cel mai mic element din vector, iar
apoi creez noul satelit si il adaug la heap. 
La final returnez satelitul radacina care are
legaturi catre restul nodurilor. */

satellite_node_t *satellite_tree(min_heap_t *heap)
{
	while (heap->size > 1) {
		satellite_node_t *satellite1 = min_heap_top(heap);
		min_heap_pop(heap);

		satellite_node_t *satellite2 = min_heap_top(heap);
		min_heap_pop(heap);

		satellite_node_t *concatenated = malloc(sizeof(satellite_node_t));
		concatenated->name = malloc(strlen(satellite1->name) + strlen(satellite2->name) + 1);
		concatenated->frequency = satellite1->frequency + satellite2->frequency;
		strcpy(concatenated->name, satellite1->name);
		strcat(concatenated->name, satellite2->name);

		concatenated->left = satellite1;
		concatenated->right = satellite2;

		min_heap_insert(heap, &concatenated);
	}
	return min_heap_top(heap);
}

/* Functie recursiva pentru eliberarea memoriei a
tuturor satelitilor. */

void free_satellite_tree(satellite_node_t *root) {
    if (!root) {
        return;
    }
    free_satellite_tree(root->left);
    free_satellite_tree(root->right);
    free(root->name);
    free(root);
}

/* Functie pentru a afisa nodurile pentru fiecare nivel din
arbore. Adauga in coada primul element si copiii sai, iar apoi
continua sa adauge in vector fiecare element si copiii sai,
daca are, si sa afiseze informatiile pentru fiecare nod si pentru
fiecare copil al sau. */

void print_levels(satellite_node_t *root, FILE *out, int nr_of_elems) {
    if (!root) {
        return;
    }
    int tree_elems = nr_of_elems * (nr_of_elems - 1);
    satellite_node_t **tree = malloc(tree_elems * sizeof(satellite_node_t *));
    int first = 0, last = 0;

    tree[last++] = root;
    while (first < last) {
        int level_size = last - first;
        for (int i = 0; i < level_size; i++) {
            satellite_node_t *node = tree[first++];
            fprintf(out, "%d-%s ", node->frequency, node->name);
            if (node->left) 
                tree[last++] = node->left;
            if (node->right) 
                tree[last++] = node->right;
        }
        fprintf(out, "\n");
    }

    free(tree);
}

/* Parcurgere a intregului arbore pentru a afla numarul de nivele
ale lui, similar cu functia de printare a nivelelor. */

int get_nr_of_levels(satellite_node_t *root, int nr_of_elems) {

    int tree_elems = nr_of_elems * (nr_of_elems - 1);
    satellite_node_t **tree = malloc(tree_elems * sizeof(satellite_node_t *));
    int first = 0, last = 0;
    int levels = 0;

    tree[last++] = root;
    while (first < last) {
        int level_size = last - first;
        levels++;
        for (int i = 0; i < level_size; i++) {
            satellite_node_t *node = tree[first++];
            if (node->left) 
                tree[last++] = node->left;
            if (node->right) 
                tree[last++] = node->right;
        }
    }

    free(tree);
    return levels;
}

/* La acest task am initializat min-heap-ul format din frunzele
arborelui, si am format elementele din vector, la care am atribuit
frecventele citite si am alocat dinamic numele fiecarui arbore, iar
apoi le-am adaugat in heap. Apoi am trimis un pointer catre radacina
arborelui creat si am afisat elementele nivel cu nivel si am eliberat
memoria. */

void task1(FILE *in, FILE *out)
{
    int nr_of_satellites;
    fscanf(in, "%d", &nr_of_satellites);
    min_heap_t *heap = min_heap_create(sizeof(satellite_node_t *), nr_of_satellites);
    for (int i = 0; i < nr_of_satellites; i++) {
        int freq; char name[15];
        satellite_node_t *satellite = malloc(sizeof(satellite_node_t));

        fscanf(in, "%d", &freq);
        satellite->frequency = freq;

        fscanf(in, "%s", name);
        satellite->name = malloc(strlen(name) + 1);
        strcpy(satellite->name, name);

        satellite->left = NULL;
        satellite->right = NULL;

        min_heap_insert(heap, &satellite);
    }
    satellite_node_t *root = satellite_tree(heap);
    print_levels(root, out, nr_of_satellites);
    min_heap_free(heap);
    free_satellite_tree(root);
}

/* La aceasta cerinta am facut acelasi lucru ca la
cerinta trecuta, doar ca, pentru a gasi codificarea
corecta, am pornit de la nodul radacina si daca cifra
din cod indica 0, atunci ma indreptam la fiul din
stanga, si daca indica 1, atunci ma indreptam catre
fiul din dreapta. Daca nodul la care am ajuns nu
avea copii atunci ii afisam numele. */

void task2(FILE *in, FILE *out)
{
    int nr_of_satellites;
    fscanf(in, "%d", &nr_of_satellites);
    min_heap_t *heap = min_heap_create(sizeof(satellite_node_t *), nr_of_satellites);
    for (int i = 0; i < nr_of_satellites; i++) {
        int freq; char name[15];
        satellite_node_t *satellite = malloc(sizeof(satellite_node_t));

        fscanf(in, "%d", &freq);
        satellite->frequency = freq;

        fscanf(in, "%s", name);
        satellite->name = malloc(strlen(name) + 1);
        strcpy(satellite->name, name);

        satellite->left = NULL;
        satellite->right = NULL;

        min_heap_insert(heap, &satellite);
    }

    satellite_node_t *root = satellite_tree(heap);
    int nr_of_code_lines;
    fscanf(in, "%d", &nr_of_code_lines);
    char code;

    /* Skip la caracterul newline dupa ce citesc nr
    de linii. */
    code = fgetc(in);
    for (int i = 0; i < nr_of_code_lines; i++) {
        code = fgetc(in);
        satellite_node_t *current = root;
        while (code != '\n') {
            if (code == '0') {
                current = current->left;
            }
            else if (code == '1') {
                current = current->right;
            }
            if (current->left == NULL && current->right == NULL) {
                fprintf(out, "%s ", current->name);
                current = root;
            }
            code = fgetc(in);
        }
        fprintf(out, "\n");
    }

    min_heap_free(heap);
    free_satellite_tree(root);
}

/* Functie recursiva cu ajutorul careia parcurg arborele,
intai subarborele stang, apoi subarborele drept, pana ajung
la nodul frunza dorit si afisez codificarea. */

void get_code(satellite_node_t *curr, char *to_be_found, char *code, int depth, FILE *out)
{
    if (curr == NULL) {
        return;
    }

    if (strcmp(curr->name, to_be_found) == 0) {
        code[depth] = '\0';
        fprintf(out, "%s", code);
        return;
    }

    code[depth] = '0';
    get_code(curr->left, to_be_found, code, depth + 1, out);
    code[depth] = '1';
    get_code(curr->right, to_be_found, code, depth + 1, out);
}

/* Am initiazizat arborele cum am facut la celelalte
cerinte, am citit numele fiecarui satelit si am obtinut
codificarea pentru fiecare nume citit. */

void task3(FILE *in, FILE *out)
{
    int nr_of_satellites;
    fscanf(in, "%d", &nr_of_satellites);
    min_heap_t *heap = min_heap_create(sizeof(satellite_node_t *), nr_of_satellites);
    for (int i = 0; i < nr_of_satellites; i++) {
        int freq; char name[15];
        satellite_node_t *satellite = malloc(sizeof(satellite_node_t));

        fscanf(in, "%d", &freq);
        satellite->frequency = freq;

        fscanf(in, "%s", name);
        satellite->name = malloc(strlen(name) + 1);
        strcpy(satellite->name, name);

        satellite->left = NULL;
        satellite->right = NULL;

        min_heap_insert(heap, &satellite);
    }

    satellite_node_t *root = satellite_tree(heap);

    int nr_of_satellites2;
    fscanf(in, "%d", &nr_of_satellites2);
    int nr_of_levels = get_nr_of_levels(root, nr_of_satellites);
    char *code = malloc(nr_of_levels);
    for (int i = 0; i < nr_of_satellites2; i++) {

        char name2[15];
        fscanf(in, "%s", name2);
        get_code(root, name2, code, 0, out);
    }

    min_heap_free(heap);
    free_satellite_tree(root);
    free(code);
}

/* Functie recursiva care returneaza parintele a doi sateliti. */
satellite_node_t* lca_for_two(satellite_node_t* root, char* name1, char* name2) {
    if (root == NULL) {
        return NULL;
    }

    if (strcmp(root->name, name1) == 0 || strcmp(root->name, name2) == 0) {
        return root;
    }

    satellite_node_t* left = lca_for_two(root->left, name1, name2);
    satellite_node_t* right = lca_for_two(root->right, name1, name2);

    if (left != NULL && right != NULL) {
        return root;
    }

    if (left != NULL) {
        return left;
    }
    return right;
}

/* Am initializat arborele ca in cerintele precedente, dar
am gasit intai parintele pentru primii doi sateliti, apoi
parintele pentru nodul parinte gasit si pentru satelitul
cu numele urmator citit, si continui pana la finalul sirului. */

void task4(FILE *in, FILE *out) {
    int nr_of_satellites;
    fscanf(in, "%d", &nr_of_satellites);
    min_heap_t *heap = min_heap_create(sizeof(satellite_node_t *), nr_of_satellites);
    for (int i = 0; i < nr_of_satellites; i++) {
        int freq; char name[15];
        satellite_node_t *satellite = malloc(sizeof(satellite_node_t));

        fscanf(in, "%d", &freq);
        satellite->frequency = freq;

        fscanf(in, "%s", name);
        satellite->name = malloc(strlen(name) + 1);
        strcpy(satellite->name, name);

        satellite->left = NULL;
        satellite->right = NULL;

        min_heap_insert(heap, &satellite);
    }

    satellite_node_t *root = satellite_tree(heap);
    int nr_of_children;
    fscanf(in, "%d", &nr_of_children);
    char children1[15];
    fscanf(in, "%s", children1);
    char children2[15];
    fscanf(in, "%s", children2);
    satellite_node_t *parent_node = lca_for_two(root, children1, children2);
    for (int i = 2; i < nr_of_children; i++) {
        char children[15];
        fscanf(in, "%s", children);
        parent_node = lca_for_two(root, parent_node->name, children);
    }
    fprintf(out, "%s", parent_node->name);
    free_satellite_tree(root);
    min_heap_free(heap);
}

/* Aici am apelat fiecare cerinta. */

int main(int argc, char *argv[])
{

    if (argc != 4) {
        fprintf(stderr, "Utilizare gresita!");
        return 1;
    }
    char *task = argv[1];
    char *input_file = argv[2];
    char *output_file = argv[3];

    FILE *in = fopen(input_file, "r");
    FILE *out = fopen(output_file, "w");

    if (strcmp(task, "-c1") == 0) {
        task1(in, out);
    } else if (strcmp(task, "-c2") == 0) {
        task2(in, out);
    } else if (strcmp(task, "-c3") == 0) {
        task3(in, out);
    } else if (strcmp(task, "-c4") == 0) {
        task4(in, out);
    } else if (strcmp(task, "-c5") == 0) {
        /*
        nu am facut
        */
    }
    fclose(in);
    fclose(out);
	
	return 0;
}