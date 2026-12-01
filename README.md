**Matrix Manipulation Program:**

This is the first project toward the goal an eventual 3DS port of Risk of Rain 2013 in C++.
This program was designed with this in mind, aiming to help me learn memory management and OOP for C++ specifically, as well as provide useful reference code for the future, thus the heavy commenting.

**Program functionality:**
Create a basic running main loop, in which the user can create and modify matrices (2-d arrays) within the terminal.
Matrices are held within the matrixHolder array, so multiple can be created and modified by the user.
Tracker for all allocations ensuring 0 hanging memory on exit.

**Specifics and goals:**
Allocate memory cleanly and optimally using only raw pointer and reference management, with no leakage. Deallocate when matrices are deleted, and a final wipe of the matrix holder upon program completion, leaving no memory unaccounted for.
Implement a class and manage various instances of it at once.

**What I learned:**
- Various C++ specific syntax for known concepts (classes, loops, etc.)
- Clean and efficient use of pointers, even implementing layers of pointers to pointers and arrays without memory leaks
- C++ specific methods to allocate and release memory
- Deep copying an array or an instance of a class using raw pointer and reference logic
- Function and operator overloading, and the rule of 3's for clean memory management when implementing and deep copying objects
- Static variable and function usage
- How the stream works, how to clear it, and how to use it to get safe user input
- Proper use of header files without causing linker errors
- GitHub usage
- CMake usage

**Next steps:**
This first project got me used to C++ and low level memory management, and other important concepts for the future of this roadmap.
Next will be a small and simple game, with the goal of learning SDL2, practicing a memory-optimized collision system, and learning how to implement visuals with C++ and SDL2.
