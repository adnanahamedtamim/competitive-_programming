// Valid positions: 1 <= pos <= getSize(root) + 1
// pos == getSize(root) + 1 appends to the array.
void insertAt(Node*& root, int pos, int value) {
    auto [before, after] = split(root, pos - 1);

    Node* added = new Node(value);
    root = merge(merge(before, added), after);
}

// Valid positions: 1 <= pos <= getSize(root)
void eraseAt(Node*& root, int pos) {
    auto [before, rest] = split(root, pos - 1);
    auto [removed, after] = split(rest, 1);

    delete removed;
    root = merge(before, after);
}
