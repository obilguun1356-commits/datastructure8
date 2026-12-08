#include "DS.h"
#include <stdio.h>
#include <stdlib.h>

static int get_len(Elm *p)
{
    if (p == NULL)
        return 0;
    return p->len;
}

static int get_h(Elm *p)
{
    if (p == NULL)
        return 0;
    return p->height;
}

static void upd(Elm *p)
{
    if (p == NULL)
        return;

    p->len = 1 + get_len(p->L) + get_len(p->R);

    if (get_h(p->L) > get_h(p->R))
        p->height = 1 + get_h(p->L);
    else
        p->height = 1 + get_h(p->R);
}

static Elm *new_elm(int x)
{
    Elm *p = malloc(sizeof(Elm));
    if (p == NULL)
        exit(1);

    p->x = x;
    p->height = 1;
    p->len = 1;
    p->L = NULL;
    p->R = NULL;
    return p;
}

static Elm *find_min(Elm *p)
{
    if (p == NULL)
        return NULL;
    while (p->L != NULL)
        p = p->L;
    return p;
}

static Elm *ins(Elm *p, int x)
{
    if (p == NULL)
        return new_elm(x);

    if (x < p->x)
        p->L = ins(p->L, x);
    else if (x > p->x)
        p->R = ins(p->R, x);

    upd(p);
    return p;
}

static Elm *del_min(Elm *p)
{
    if (p == NULL)
        return NULL;

    if (p->L == NULL) {
        Elm *r = p->R;
        free(p);
        return r;
    }

    p->L = del_min(p->L);
    upd(p);
    return p;
}

static Elm *del(Elm *p, int x)
{
    if (p == NULL)
        return NULL;

    if (x < p->x) {
        p->L = del(p->L, x);
    } else if (x > p->x) {
        p->R = del(p->R, x);
    } else {
        if (p->L == NULL) {
            Elm *r = p->R;
            free(p);
            return r;
        }
        if (p->R == NULL) {
            Elm *l = p->L;
            free(p);
            return l;
        }

        Elm *m = find_min(p->R);
        p->x = m->x;
        p->R = del_min(p->R);
    }

    upd(p);
    return p;
}

static void inorder_rec(Elm *p)
{
    if (p == NULL)
        return;

    inorder_rec(p->L);
    printf("%d %d %d\n", p->x, p->len, p->height);
    inorder_rec(p->R);
}

/*
  `ptree`-ийн зааж байгаа модонд `x` утгыг оруулна.
  Оруулахдаа хоёртын хайлтын модны зарчмаар оруулах бөгөөд оруулсан
  байрлалаас дээшхи өвөг эцгийн `len`, `height` утгууд өөрчлөгдөнө.
  Мод хоосон байсан бол `ptree->root` хаяг өөрчлөгдөж шинээр орсон оройг заана.
 */
void bs_put(BST *ptree, int x)
{
    ptree->root = ins(ptree->root, x);
}

/*
  `ptree`-ийн зааж байгаа модноос `x` утгыг хайн олдсон оройн `Elm*` хаягийг буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
  Мод дандаа ялгаатай элементүүд хадгална гэж үзэж болно.
 */
Elm *bs_get(const BST *ptree, int x)
{
    Elm *p = ptree->root;

    while (p != NULL) {
        if (p->x == x)
            return p;

        if (x < p->x)
            p = p->L;
        else
            p = p->R;
    }

    return NULL;
}

/*
  Устгах функц: ХХМноос `x` утгыг хайж олоод устгана.
  Олдохгүй бол юу ч хийхгүй.
 */
void bs_del(BST *ptree, int x)
{
    ptree->root = del(ptree->root, x);
}

/*
  Хамгийн багыг устгах функц: ХХМноос хамгийг бага утгыг нь устгах функц.
  Устгасан утгыг буцаана.
 */
int bs_delMin(BST *ptree)
{
    Elm *p = find_min(ptree->root);
    int x = p->x;

    ptree->root = del_min(ptree->root);

    return x;
}

/*
  ХХМыг inorder дарааллаар, нэг мөрөнд нэг утга хэвлэнэ.
 */
void bs_inorder(const BST *ptree)
{
    inorder_rec(ptree->root);
}

/*
  ХХМноос `x` утгаас эрс бага буюу тэнцүү байх хэдэн орой байгааг олж буцаана.
  Өөрөөр хэлбэл хоёртын хайлтын модны утгуудыг өсөх дарааллаар байрлуулбал
  `x`-ийг оролцуулаад өмнө хэдэн тоо байх вэ? гэсэн үг.
  `x` утга заавал модонд байх албагүй.
 */
int bs_rank(const BST *ptree, int x)
{
    Elm *p = ptree->root;
    int count = 0;

    while (p != NULL) {
        if (x < p->x) {
            p = p->L;
        } else {
            count += get_len(p->L) + 1;
            p = p->R;
        }
    }

    return count;
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модонд хэдэн орой байгааг олж буцаана.
  Олдохгүй бол -1-ийг буцаана.
 */
int bs_size(const BST *ptree, int x)
{
    Elm *p = bs_get(ptree, x);

    if (p == NULL)
        return -1;

    return p->len;
}

/*
  XXMноос `x`-ээс бага буюу тэнцүү байх хамгийн их утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_floor(const BST *ptree, int x)
{
    Elm *p = ptree->root;
    Elm *res = NULL;

    while (p != NULL) {
        if (p->x == x)
            return p;

        if (p->x > x) {
            p = p->L;
        } else {
            res = p;
            p = p->R;
        }
    }

    return res;
}

/*
  XXMноос `x`-ээс их буюу тэнцүү байх хамгийн бага утгын `Elm *` хаягийг олж буцаана.
  Олдохгүй бол `NULL` хаягийг буцаана.
 */
Elm *bs_ceiling(const BST *ptree, int x)
{
    Elm *p = ptree->root;
    Elm *res = NULL;

    while (p != NULL) {
        if (p->x == x)
            return p;

        if (p->x < x) {
            p = p->R;
        } else {
            res = p;
            p = p->L;
        }
    }

    return res;
}

/*
  ХХМноос `x` утгатай оройг хайж олоод, тухайн оройд суурилсан
  дэд модны өндөр хэд байгааг олж буцаана. Олдохгүй бол -1-ийг буцаана.
 */
int bs_height(const BST *ptree, int x)
{
    Elm *p = bs_get(ptree, x);

    if (p == NULL)
        return -1;

    return p->height;
}
