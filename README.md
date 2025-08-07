# Parallel Merge Sort Implementation

This project implements a parallel merge sort algorithm using multiple processes in C. The implementation demonstrates parallel processing concepts using POSIX processes, shared memory, and process coordination.

## Features

- **Parallel Sorting**: Splits the input array into chunks and sorts each chunk in a separate child process
- **Shared Memory**: Uses `mmap()` for shared memory between parent and child processes
- **Process Coordination**: Demonstrates proper process creation, synchronization, and cleanup
- **macOS Compatible**: Fully compatible with macOS and other Unix-like systems
- **Error Handling**: Includes proper error handling and memory management

## Algorithm Overview

1. **Data Distribution**: The input array is split into equal-sized chunks
2. **Parallel Sorting**: Each chunk is sorted independently in a separate child process
3. **Sequential Merging**: The sorted chunks are merged sequentially in the parent process
4. **Result Output**: The final sorted array is displayed

## Key Components

### Data Structures
- `processsortargs`: Contains sorted array chunks and boundary information
- Shared memory arrays for inter-process communication

### Functions
- `process_sort()`: Sorts individual chunks in child processes
- `merge_two_arrays()`: Merges two sorted arrays
- `MergeSort()`: Recursive merge sort implementation (from projectutility.c)

### Process Management
- Uses `fork()` to create child processes
- `wait()` to synchronize parent and child processes
- `mmap()` for shared memory allocation

## Compilation and Execution

```bash
# Compile the program
gcc -o mainprocesses mainprocesses.c -lpthread

# Run the program
./mainprocesses
```

## Output Example

```
431 192 416 373 262 342 111 338 99 442 95 281 427 397 311 289 160 306 485 15 

Sorted Chunk: 1
192 262 373 416 431 
Sorted Chunk: 2
99 111 338 342 442 
Sorted Chunk: 3
95 281 311 397 427 
Sorted Chunk: 4
15 160 289 306 485 
Final Sorted Array:
15 95 99 111 160 192 262 281 289 306 311 338 342 373 397 416 427 431 442 485 
```

## Configuration

The algorithm can be configured by modifying these constants in `mainprocesses.c`:

- `N`: Total number of elements to sort (default: 20)
- `num_workers`: Number of parallel processes (default: N/5)
- `COLS`: Size of each chunk (default: 5)

## Technical Details

### Shared Memory Management
- Uses `mmap()` with `MAP_SHARED | MAP_ANONYMOUS` flags
- Memory is automatically cleaned up when processes exit
- No manual memory deallocation required for shared memory

### Process Synchronization
- Parent process waits for all child processes using `wait()`
- No semaphores needed for this simplified version
- Sequential merging avoids complex inter-process coordination

### Error Handling
- Checks for `fork()` failures
- Validates memory allocation
- Proper cleanup of resources

## Performance Characteristics

- **Sorting Phase**: O(n log n) with parallel speedup
- **Merging Phase**: O(n) sequential merging
- **Memory Usage**: O(n) additional space for temporary arrays
- **Process Overhead**: Minimal due to efficient shared memory usage

## Dependencies

- Standard C libraries
- POSIX system calls
- `projectutility.c` (contains MergeSort implementation)

## Future Enhancements

1. **Parallel Merging**: Implement parallel merging using multiple processes
2. **Dynamic Chunking**: Adaptive chunk sizes based on system capabilities
3. **Load Balancing**: Distribute work more evenly across processes
4. **Memory Optimization**: Reduce memory usage with in-place operations

## Troubleshooting

### Common Issues
1. **Segmentation Faults**: Usually caused by invalid memory access in shared memory
2. **Process Hanging**: Check for proper `wait()` calls
3. **Memory Leaks**: Ensure proper cleanup of allocated memory

### Debugging
- Add `printf()` statements to track process execution
- Use `gdb` for debugging memory issues
- Check system resources with `top` or `ps`

## License

This implementation is provided as educational material for understanding parallel processing concepts in C. 