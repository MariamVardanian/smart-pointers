# smart-pointers

I built my own versions of shared_ptr and unique_ptr to learn how C++ handles memory and ownership.

## How it works

* **shared_ptr**: Uses a ControlBlock to keep track of how many people are using the pointer. It deletes the data once the count hits zero.
* **unique_ptr**: Only one person can own the data. I disabled copying to make sure it stays unique. It also supports custom deleters like the myDeleter I wrote in the test file.
* **Tests**: I included shared_main.cpp and unique_pointer_main.cpp to show that constructors, move logic, and assignments all work.

## Files included

* **shared_ptr.h** and **shared_ptr.impl.h**
* **unique_pointer.h** and **unique_pointer.impl.h**
* **shared_main.cpp** and **unique_pointer_main.cpp**
