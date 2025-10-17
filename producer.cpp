// producer.cpp
// A producer program that generates random numbers and adds them to a shared buffer using semaphores for synchronization.
// Devon Morris

#include <iostream>
#include <thread>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>

const int bufferSize = 2;

struct sharedBuffer
{
    int buffer[bufferSize];   // Shared buffer to store data
    sem_t mutex, empty, full; // Semaphores for synchronization
};

int main()
{
    srand(time(nullptr)); // Random number generator

    // Create and set up a shared memory region for the shared buffer
    int fd = shm_open("/shared_memory", O_CREAT | O_RDWR, 0666);
    ftruncate(fd, sizeof(sharedBuffer));
    sharedBuffer *buffer = static_cast<sharedBuffer *>(mmap(NULL, sizeof(sharedBuffer), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0));

    // Initialize semaphores to control access to the shared buffer
    sem_init(&buffer->mutex, 1, 1);
    sem_init(&buffer->empty, 1, bufferSize);
    sem_init(&buffer->full, 1, 0);

    auto producer = [&]()
    {
        int item;
        while (true)
        {
            item = rand() % 100; // Produces a random number 0 to 99

            sem_wait(&buffer->empty); // Wait if there are no empty slots in the buffer
            sem_wait(&buffer->mutex); // Get the mutex to access the buffer safely

            // Find an empty slot in the buffer and store the produced item
            for (size_t i = 0; i < bufferSize; i++)
            {
                if (buffer->buffer[i] == 0)
                {
                    buffer->buffer[i] = item;
                    break;
                }
            }

            std::cout << "Produced: " << item << std::endl; // Print the produced item

            sem_post(&buffer->mutex); // Release the mutex
            sem_post(&buffer->full);  // Signal that a slot is filled in the buffer

            sleep(rand() % 3); // Sleep for a random time otherwise it goes too fast
        }
    };

    std::thread producerThread(producer); // Create a producer thread

    producerThread.join(); // Wait for the producer thread to finish

    return 0;
}
