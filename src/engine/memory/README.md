# Memory

**You are in:** [start](../../README.md) > [src](../..) > [engine](..) > **memory**

**This folder:** Handing out memory.

## How it works

- Hands out blocks of the console's memory to the parts of the game that ask for them, and takes them back.
- Each heap (an area of memory shared out this way) keeps a list of its blocks in address order. A heap can grow up from its start or down from its end.
- A new block goes where the next one fits, or in the first gap big enough; every block starts on the heap's alignment (an address that is a multiple of a set number).
- A part may also borrow scratch space at the far end of the free space for a moment, without making a block.
- The flPS2 copy and fill functions move memory 4, 16, 32 or 64 bytes at a time.

Built into the main executable. A file whose name ends in `_f1` or `_f2` is for File 1 or File 2 only; the others are for both games.

## Files here

### [block_copy.c](block_copy.c)

| Function | What it does |
|---|---|
| `flPS2_Mem_move` | Copies count words (4 bytes each) from src to dst; count must be at least 1 |
| `flPS2_Mem_move16` | Copies count 16-byte blocks from src to dst, four words at a time; count must be at least 1 |
| `flPS2_Mem_move16_8A` | Copies count 16-byte blocks, each as two doublewords (src and dst on 8-byte bounds); count must be at least 1 |
| `flPS2_Mem_move16_16A` | Copies count 16-byte blocks, each as one quadword (src and dst on 16-byte bounds); count must be at least 1 |
| `flPS2_Mem_move32` | Copies count 32-byte blocks from src to dst, eight words at a time; count must be at least 1 |
| `flPS2_Mem_move32_8A` | Copies count 32-byte blocks, each as four doublewords; count must be at least 1 |
| `flPS2_Mem_move32_16A` | Copies count 32-byte blocks, each as two quadwords; count must be at least 1 |
| `flPS2_Mem_move64` | Copies count 64-byte blocks (a 4 by 4 matrix each), each as four quadwords; count must be at least 1 |
| `flPS2_Clear_Mem` | Zeroes count words (4 bytes each) from dst on; count must be at least 1 |
| `flPS2_Clear_Mem16_16A` | Zeroes count quadwords (16 bytes each) from dst on; count must be at least 1 |
| `flPS2_Fill_Mem` | Stores the 32-bit value into count words in a row; count must be at least 1 |
| `flPS2_Fill_Mem16_16A` | Stores the 16-byte value into count quadwords in a row; count must be at least 1 |
| `flMemset` | Fills size bytes at p with value, one byte at a time |
| `flMemcpy` | Copies n bytes from src to dst, one byte at a time |

### [block_heap.c](block_heap.c)

| Function | What it does |
|---|---|
| `plmemInit` | Sets up heap mem over size bytes from base, with count block records, every block aligned to align bytes (its address a multiple of it), growing up from base ... |
| `plmemRegister` | Reserves a block of size bytes where the next block goes, at the heap's own alignment, and answers its handle (0 when it does not fit) |
| `plmemRegisterAlign` | Reserves size bytes where the next block goes (heap->memnow): an upward heap puts it there and moves memnow past it, aligned up to align; a downward heap puts ... |
| `plmemRegisterS` | Reserves size bytes in the first gap between blocks that holds it (an upward heap looks from its lowest address, a downward one from its highest), else where ... |
| `plmemTemporaryUse` | Answers a scratch address for size bytes at the far end of the heap's free space, without making a block, for memory needed only for a moment |
| `plmemRetrieve` | Answers the address of the block with this handle, or 0 when the handle is 0 or too big |
| `plmemRelease` | Frees the block with this handle: its record becomes free and it leaves the address list |
| `plmemCompact` | Slides the blocks together, in address order, to the heap's start (upward) or end (downward), closing the gaps between them; answers where the next block now ... |
| `plmemGetFreeSpace` | Answers the bytes still free between where the next block goes and the heap's far end, less the space kept for scratch use (tmemsize) |
| `plmemPullHandle` | Answers the number of the first free block record (size 0), cleared, or HEAP_NONE when every record is in use; the callers hand out that number plus 1 as the ... |
| `plmemAppendBlockList` | Links block record slot into the address list in its place (not at the end, whatever its name says): in front of the first block above it (upward heaps) or ... |
| `Heap_Blocks` | Answers the heap's table of block records |
| `Heap_NextOf` | Answers the block after block in the address list |
| `plmemDeleteBlockList` | Takes block record slot out of the address list; when the list becomes empty, the next block goes at the heap's start again |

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
| `flAllocMemory` | Takes size bytes from the bottom of the linear heap (the pool that is used up in order and given back all at once) and answers their address |
| `flGetFrame` | Notes how far the linear heap's bottom has filled (into mark), so flReleaseFrame can give back everything taken after |
| `flReleaseFrame` | Gives back everything taken from the linear heap since mark was noted (flGetFrame) |
| `flAllocMemoryS` | Takes size bytes from the top of the linear heap and answers their address |
| `flPS2GetSystemMemoryHandle` | Takes a block of size bytes from the system heap and answers its handle (0 when there is no room) |
| `flPS2ReleaseSystemMemory` | Gives back the system heap block with this handle (the number flPS2GetSystemMemoryHandle gave for it) |
| `flPS2GetSystemBuffAdrs` | Answers the address of the system heap block with this handle |
| `flCompact` | Tidies the system heap |
| `mflInit` | mflInit: mfl stands for Capcom's engine memory manager |
| `mflRegisterS` | Takes a block of size bytes from the system heap, in the first gap between blocks that holds it (plmemRegisterS), and answers its handle (0 when no gap is big ... |
| `mflRegister` | mflRegister: mfl stands for Capcom's engine memory manager |
| `mflTemporaryUse` | mflTemporaryUse: mfl stands for Capcom's engine memory manager |
| `mflRetrieve` | mflRetrieve: mfl stands for Capcom's engine memory manager |
| `mflRelease` | mflRelease: mfl stands for Capcom's engine memory manager |
| `mflCompact` | mflCompact: mfl stands for Capcom's engine memory manager |

Made by `tools/signs.py`.
