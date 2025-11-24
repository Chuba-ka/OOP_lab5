#include "stack/FixedBlockMemoryResource.hpp"
#include <algorithm>
#include <stdexcept>

FixedBlockMemoryResource::FixedBlockMemoryResource()
{
    BlockHeader *initial = new (buffer) BlockHeader{BLOCK_SIZE, false, nullptr};
    all_blocks.push_back(initial);
    free_list.push_back(initial);
}

FixedBlockMemoryResource::~FixedBlockMemoryResource()
{
    all_blocks.clear();
    free_list.clear();
}

void *FixedBlockMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment)
{
    if (bytes == 0)
        bytes = 1;
    if (alignment == 0)
        alignment = alignof(std::max_align_t);

    for (auto it = free_list.begin(); it != free_list.end(); ++it)
    {
        BlockHeader *header = *it;
        std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(header + 1);
        std::uintptr_t aligned = (addr + alignment - 1) & ~(alignment - 1);
        std::size_t padding = aligned - addr;

        if (header->size >= sizeof(BlockHeader) + padding + bytes)
        {
            std::size_t total_needed = sizeof(BlockHeader) + padding + bytes;
            if (header->size > total_needed + sizeof(BlockHeader))
            {
                char *remaining = reinterpret_cast<char *>(header) + total_needed;
                BlockHeader *new_header = new (remaining) BlockHeader{
                    header->size - total_needed, false, nullptr};
                header->size = total_needed;
                all_blocks.push_back(new_header);
                free_list.push_back(new_header);
            }
            free_list.erase(it);
            header->used = true;
            return reinterpret_cast<void *>(aligned);
        }
    }

    char *current = buffer;
    for (BlockHeader *h : all_blocks)
    {
        char *end = reinterpret_cast<char *>(h) + h->size;
        if (end > current)
            current = end;
    }

    std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(current + sizeof(BlockHeader));
    std::uintptr_t aligned = (addr + alignment - 1) & ~(alignment - 1);
    std::size_t padding = aligned - addr;
    std::size_t total_size = sizeof(BlockHeader) + padding + bytes;

    if (current + total_size > buffer + BLOCK_SIZE)
    {
        throw std::bad_alloc();
    }

    BlockHeader *header = new (current) BlockHeader{total_size, true, nullptr};
    all_blocks.push_back(header);
    return reinterpret_cast<void *>(aligned);
}

void FixedBlockMemoryResource::do_deallocate(void *p, std::size_t bytes, std::size_t alignment)
{
    if (!p)
        return;

    char *ptr = static_cast<char *>(p);
    std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(ptr);
    std::uintptr_t aligned = (addr + alignment - 1) & ~(alignment - 1);
    std::size_t padding = aligned - addr;
    char *header_ptr = ptr - padding - sizeof(BlockHeader);
    BlockHeader *header = reinterpret_cast<BlockHeader *>(header_ptr);

    if (!header->used)
        return;
    header->used = false;
    free_list.push_back(header);
    merge_with_neighbors(header_ptr);
}

bool FixedBlockMemoryResource::do_is_equal(const std::pmr::memory_resource &other) const noexcept
{
    return this == &other;
}

void FixedBlockMemoryResource::merge_with_neighbors(void *header_ptr)
{
    BlockHeader *header = static_cast<BlockHeader *>(header_ptr);
    char *start = reinterpret_cast<char *>(header);
    char *end = start + header->size;

    BlockHeader *prev = nullptr;
    BlockHeader *next = nullptr;

    for (BlockHeader *h : all_blocks)
    {
        char *h_start = reinterpret_cast<char *>(h);
        char *h_end = h_start + h->size;
        if (h_end == start && !h->used)
            prev = h;
        if (h_start == end && !h->used)
            next = h;
    }

    if (prev && next)
    {
        prev->size += header->size + next->size;
        remove_from_free_list(next);
        all_blocks.remove(next);
        remove_from_free_list(header);
        all_blocks.remove(header);
        free_list.push_back(prev);
    }
    else if (prev)
    {
        prev->size += header->size;
        remove_from_free_list(header);
        all_blocks.remove(header);
    }
    else if (next)
    {
        header->size += next->size;
        remove_from_free_list(next);
        all_blocks.remove(next);
    }
    else
    {
        free_list.push_back(header);
    }
}

void FixedBlockMemoryResource::remove_from_free_list(void *header_ptr)
{
    BlockHeader *header = static_cast<BlockHeader *>(header_ptr);
    auto it = std::find(free_list.begin(), free_list.end(), header);
    if (it != free_list.end())
        free_list.erase(it);
}