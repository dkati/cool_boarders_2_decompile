
void Figure_PlaceAt(Figure *a, RiderStart *b, void *coord) {
    a->list = b->list;
    a->model = b->model;
    a->rootHeight = b->rootHeight;
    a->root = b->root;
    a->root->coord.t[1] = a->rootHeight;
    a->root->super = TO32(coord);
}
