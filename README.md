# Producer-Consumer Problem with Shared Memory and Semaphores

This is a C++ program that demonstrates the Producer-Consumer problem using shared memory and semaphores in a Linux/Unix environment. The producer generates items and places them in a shared buffer, while the consumer removes items from the buffer. This implementation ensures mutual exclusion and proper synchronization between the producer and consumer.

## How to Compile:

You must be on a Linux or Unix-based environment to compile and run these programs.

You can compile the programs using any modern C++ compiler that supports POSIX APIs, such as g++ or clang++.

For example, using g++:

g++ producer.cpp -pthread -lrt -o producer

g++ consumer.cpp -pthread -lrt -o consumer

These commands will build the needed executables.

## How to Run:

After compilation, you can run the producer and consumer programs in the same terminal. Open a terminal and navigate to the directory containing the executables, then run:

./producer & ./consumer &

This command starts the producer and consumer processes in the background.

## Implementation Details

- The producer and consumer programs use shared memory to create a common buffer accessible by both processes.
- Developed and tested on Linux/Unix systems using POSIX shared memory and semaphores.
- Semaphores (mutex, empty, and full) are used to ensure proper synchronization between the producer and consumer.
- The producer generates random items and adds them to the buffer.
- The consumer retrieves items from the buffer.
- The buffer has a maximum size of 2 items.

## Author

Devon Morris
