#ifndef GUARD_HPP
#define GUARD_HPP

#include <pthread.h>

// Locks a mutex when created and unlocks it when it goes out of scope, also on return or exception
class Guard {
public:
    explicit Guard(pthread_mutex_t& mutex) : mutex(mutex) { pthread_mutex_lock(&mutex); }
    ~Guard() { pthread_mutex_unlock(&mutex); }

    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;

private:
    pthread_mutex_t& mutex;
};

#endif
