# Memory

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **memory**

**This folder:** Handing out memory.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [block_copy.c](block_copy.c)

| Function | What it does |
|---|---|
| `flPS2_Mem_move` | Copies count words from src to dst; count must be at least 1 |
| `flPS2_Mem_move16` | Copies count 16-byte blocks (count at least 1) from src to dst, one block per pass |
| `flPS2_Mem_move16_8A` | Copies count 16-byte blocks (count is at least 1), moving each as two doublewords |
| `flPS2_Mem_move32` | Copies count 32-byte blocks (count at least 1) from src to dst, one block per pass |
| `flPS2_Mem_move32_16A` | Copies count blocks of two 16-byte units from src to dst; count must be at least 1 |
| `flPS2_Fill_Mem` | Stores a 32-bit value into count consecutive words (count is at least 1) |
| `flMemset` | Fills size bytes at p with value |
| `flMemcpy` | Copies n bytes |

### [block_heap.c](block_heap.c)

| Function | What it does |
|---|---|
| `plmemInit` | Sets up a block allocator over a memory range with a table of block records |
| `plmemRegister` | Reserves a block of the given size at the allocator's default alignment and returns its handle |
| `plmemRegisterAlign` | Allocates size bytes where the next block goes (heap->memnow): upward heaps place it at cur and move cur past it, aligned up to align; downward heaps place it ... |
| `plmemRegisterS` | A block of size bytes in the first gap between blocks that holds it (upward heaps from the lowest address, downward ones from the highest), else after the last ... |
| `plmemTemporaryUse` | Returns a scratch address for `size` bytes at the far end of the heap, without making a block; it compacts first when the free space is too small, and returns ... |
| `plmemRetrieve` | Returns the address of the block with the given handle, or 0 when the handle is invalid |
| `plmemRelease` | Frees the block with the given handle; returns 0 when the handle is invalid or the block is not in use |
| `plmemCompact` | Moves the blocks together (towards the start or the end of the heap), in address order; returns where the next block goes |
| `plmemGetFreeSpace` | Returns the bytes still free in the allocator, counting up or down depending on its direction |
| `plmemPullHandle` | plmemPullHandle: memory allocator, take a free block record (Capcom's name; it returns a record index, and the callers hand out that index plus 1 as the handle) |
| `plmemAppendBlockList` | Links block slot into the address-ordered list (in order, not at the end, whatever Capcom's name says): in front of the first block above it (upward heaps) or ... |
| `Heap_Blocks` | Returns the heap's block record array |
| `Heap_NextOf` | Returns the block that follows the given one |
| `plmemDeleteBlockList` | Unlinks block slot from the address list; when the list becomes empty, heap->memnow goes back to base |

### [frame_memory.c](frame_memory.c)

| Function | What it does |
|---|---|
| `fmsInitialize` | fmsInitialize: sets up an empty block to hand memory out of (fms: frame memory allocator) |
| `fmsAllocMemory` | fmsAllocMemory: hands out a piece of the block |
| `fmsGetFrame` | fmsGetFrame: notes how far the block is used right now, to come back to later (fms: frame memory allocator) |
| `fmsReleaseFrame` | fmsReleaseFrame: goes back to a note made by fmsGetFrame, freeing everything taken from that end since (fms: frame memory allocator) |

### [pl_memory.c](pl_memory.c)

| Function | What it does |
|---|---|
| `plReport` | By its name and its callers, a report for the programmers, such as "could not load this picture". In the finished game it builds the line (fmt is the pattern, ... |
| `plMemset` | Fills a block of memory with one value (memset: "set memory"), a byte at a time; a byte is the smallest piece of memory, one number from 0 to 255 |
| `plMemmove` | Copies a block of memory to another place (memmove: "move memory"), safely even when the two places overlap |

### [system_heap.c](system_heap.c)

| Function | What it does |
|---|---|
| `flAllocMemory` | Allocates from the bottom of the engine's linear heap |
| `flGetFrame` | Marks the engine heap's bottom position |
| `flReleaseFrame` | Frees everything allocated from the engine heap since the mark |
| `flAllocMemoryS` | Allocates from the top of the engine's linear heap |
| `flPS2GetSystemMemoryHandle` | Block memory with a retry: when it's full, wait for the GPU to let go of everything, compact, try again |
| `flPS2ReleaseSystemMemory` | Releases a block of movable system memory by handle |
| `flPS2GetSystemBuffAdrs` | Returns the address of a movable system memory block |
| `flCompact` | Waits for the graphics DMA to finish, compacts the movable memory blocks, then fixes the render resources' DMA references |
| `mflInit` | Sets up the system allocator over a memory range, with 4096 block records |
| `mflRegisterS` | Takes a block of the given size from the system heap, in the first gap between blocks that holds it (plmemRegisterS), and returns its handle |
| `mflRegister` | Takes a block of the given size from the system heap, at the end of the used area (plmemRegister), and returns its handle |
| `mflTemporaryUse` | Takes temporary memory from the system allocator |
| `mflRetrieve` | Returns the address of a block in the system allocator |
| `mflRelease` | Frees a block of the system allocator |
| `mflCompact` | Compacts the system heap and returns where its next block goes |

Made by `tools/signs.py`.
