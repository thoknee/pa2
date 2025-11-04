#include <cstring>
#include <db/BTreeFile.hpp>
#include <db/Database.hpp>
#include <db/IndexPage.hpp>
#include <db/LeafPage.hpp>
#include <stdexcept>
#include <vector>
#include <limits>

using namespace db;

BTreeFile::BTreeFile(const std::string &name, const TupleDesc &td, size_t key_index)
    : DbFile(name, td), key_index(key_index) {}

void BTreeFile::insertTuple(const Tuple &t) {

}


void BTreeFile::deleteTuple(const Iterator &it) {
  // Do not implement
}

Tuple BTreeFile::getTuple(const Iterator &it) const {
    BufferPool &bp = getDatabase().getBufferPool();

    // Fetch the page corresponding to this iterator
    PageId pid{name, it.page};
    Page &p = bp.getPage(pid);

    // Reinterpret the page as a LeafPage
    LeafPage leaf(p, td, key_index);

    // Get the tuple at that slot index
    return leaf.getTuple(it.slot);
}

void BTreeFile::next(Iterator &it) const {

}

Iterator BTreeFile::begin() const {
  // TODO pa2

}

Iterator BTreeFile::end() const {
  // TODO pa2
    return {*this, numPages, 0};
}
