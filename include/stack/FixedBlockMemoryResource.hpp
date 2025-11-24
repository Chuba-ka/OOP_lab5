#pragma once
#include <memory_resource>
#include <list>
#include <cstddef>

class FixedBlockMemoryResource : public std::pmr::memory_resource
{
public:
    FixedBlockMemoryResource();
    ~FixedBlockMemoryResource();

private:
    void *do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void *p, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource &other) const noexcept override;

    void merge_with_neighbors(void *header_ptr);
    void remove_from_free_list(void *header_ptr);

    static constexpr std::size_t BLOCK_SIZE = 1024 * 64; // 64 KB
    alignas(std::max_align_t) char buffer[BLOCK_SIZE];

    struct BlockHeader
    {
        std::size_t size;
        bool used;
        BlockHeader *next_free;
    };

    std::list<BlockHeader *> free_list;
    std::list<BlockHeader *> all_blocks;
};