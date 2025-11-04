#include <db/LeafPage.hpp>
#include <stdexcept>

using namespace db;

LeafPage::LeafPage(Page &page, const TupleDesc &td, size_t key_index) : td(td), key_index(key_index) {
  // TODO pa2


   const size_t L = sizeof(LeafPageHeader);

   capacity = static_cast<uint16_t>((DEFAULT_PAGE_SIZE - L) / (td.length()));

   header = reinterpret_cast<LeafPageHeader*>(page.data());
   data = reinterpret_cast< uint8_t*>(page.data() + L);

//    header->next_leaf = 0;
//    header->size = 0;

}

bool LeafPage::insertTuple(const Tuple &t) {
  // TODO pa2
    const size_t tuple_size = td.length();
    const size_t key_offset = td.offset_of(key_index);

    int key_new = std::get<int>(t.get_field(key_index));

    uint16_t n = header->size;

    uint16_t pos = 0;
    // Find position where key "could" go
    while (pos < n) {
        int key_existing;
        std::memcpy(&key_existing, data + pos * tuple_size + key_offset, sizeof(int));
        if (key_existing >= key_new) {
            break;
        }
        pos++;
    }

    // Check if key is equal, and if so overwrite
    if (pos < n) {
        int key_existing;
        std::memcpy(&key_existing, data + pos * tuple_size + key_offset, sizeof(int));
        if (key_existing == key_new) {
            td.serialize(data + pos * tuple_size, t);
            return (header->size == capacity);
        }
    }

    // Otherwise, shift everything down
    if (pos < n) {
        std::memmove(data + (pos + 1) * tuple_size,data + pos * tuple_size,(n - pos) * tuple_size);
    }

    // Insert tuple
    td.serialize(data + pos * tuple_size, t);
    header->size++;

    return (header->size == capacity);
}

int LeafPage::split(LeafPage &new_page) {
  // TODO pa2

    const size_t tuple_size = td.length();
    const size_t key_offset = td.offset_of(key_index);


    size_t n = header->size;
    // Current next_leaf
    size_t old_next = header->next_leaf;

    size_t mid = n/2;

    // Find the middle key value to return
    int middleKey = 0;
    std::memcpy(&middleKey, data + static_cast<size_t>(mid) * tuple_size + key_offset, sizeof(int));

    // inserts second half of the tuples to the new_page
    for (uint16_t i = mid; i < n; ++i) {
        db::Tuple t = getTuple(i);
        new_page.insertTuple(t);
    }

    // Finds the first key of the new_page
    int next_key;
    std::memcpy(&next_key, data + mid * tuple_size + key_offset, sizeof(int));


    header->size = mid;
    // Sets next_leaf to the first key of new_page
    header->next_leaf = next_key;
    new_page.header->next_leaf = old_next;

    return middleKey;


}

Tuple LeafPage::getTuple(size_t slot) const {
    const size_t ts = td.length();
    const uint8_t* ptr = data + slot * ts;
    return td.deserialize(ptr);
}
