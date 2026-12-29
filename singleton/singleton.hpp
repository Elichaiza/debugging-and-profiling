#ifndef SINGLETON_HPP
#define SINGLETON_HPP

#include "guard.hpp"

// Gives every class that derives from it a single shared instance.
// The class derives from Singleton<itself>, declares it a friend and keeps its constructor private.
template <typename Derived>
class Singleton {
public:
    static Derived& getInstance() {
        Guard guard(mutex); // two threads that arrive first together still create one instance
        if (instance == nullptr) instance = new Derived();
        return *instance; // lives until the program ends
    }

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

protected:
    Singleton() = default;
    ~Singleton() = default;

private:
    static inline Derived* instance = nullptr;
    static inline pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
};

#endif
