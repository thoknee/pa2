#include <db/IndexPage.hpp>
#include <stdexcept>

using namespace db;

IndexPage::IndexPage(Page &page) {



    const size_t H = sizeof(IndexPageHeader);
    const size_t K = sizeof(int);
    const size_t C = sizeof(size_t);
    capacity = static_cast<uint16_t>((DEFAULT_PAGE_SIZE - H - C) / (K + C));

    header = reinterpret_cast<IndexPageHeader*>(page.data());
    keys = reinterpret_cast<int*>(page.data() + H);
    children = reinterpret_cast<size_t*>(page.data() + H + capacity * K);

//    header->size = 0;
//    header->index_children = false;

}


bool IndexPage::shift(size_t index) {

    for (size_t i = header->size; i > index; --i) {
        keys[i] = keys[i - 1];
    }

    for (size_t i = header->size + 1; i > index + 1; --i) {
        children[i] = children[i - 1];
    }
    return true;

}

bool IndexPage::insert(int key, size_t child) {

    if (header->size >= capacity) {
        return true;
    }
    else if (header->size == 0) {
        keys[0] = key;
        children[0] = child;
//        children[0] = 0;
        header->size++;
        return header->size == capacity;
    } else if (key > keys[header->size - 1]) {
        keys[header->size] = key;
        children[header->size + 1] = child;
        header->size++;
        return header->size == capacity;
    } else if (key < keys[0]) {
        shift(0);

        keys[0] = key;
        children[1] = child;
        header->size++;
        return header->size == capacity;
    } else {
        for (int i = 0; i < header->size - 1; ++i) {
            if (key > keys[i] && key < keys[i + 1]) {
                shift(i + 1);

                keys[i + 1] = key;
                children[i + 2] = child;
                header->size++;
                return header->size == capacity;
            }
        }
//        header->size++;
//        return header->size == capacity;
        keys[header->size] = key;
        children[header->size + 1] = child;
        header->size++;
        return header->size == capacity;
    }

}

int IndexPage::split(IndexPage &new_page) {

    size_t n = header->size;

    size_t mid = n/2;

    int sep = keys[mid];
    new_page.header->index_children = header->index_children;
    new_page.header->size = 0;
    new_page.children[0] = children[mid + 1];

    for(size_t i = mid + 1; i < n; i++){
        new_page.insert(keys[i], children[i + 1]);
    }

    header->size = mid;

    return sep;

}
