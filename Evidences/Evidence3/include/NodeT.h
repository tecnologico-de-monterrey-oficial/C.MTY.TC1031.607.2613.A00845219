template <typename T>
struct NodeT {
    T data;
    int count;
    NodeT<T>* left;
    NodeT<T>* right;

    NodeT(T data) : data(data), count(1), left(nullptr), right(nullptr) {}
};