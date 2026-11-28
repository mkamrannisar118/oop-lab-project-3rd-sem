THE LOCKER HEIST - C++ PROJECT

FILES
- main.cpp: program entry point
- heist.h: declarations, structures, enums, and DynamicArray<T>
- heist.cpp: class implementations and game engine
- clue.txt, locations.txt, characters.txt: game profile and clue data
- rules.txt: game settings
- about.txt: game information
- leader/scoreBoard.txt: persistent results

RUN IN VISUAL STUDIO
1. Create a new Empty C++ Console Project.
2. Add main.cpp and heist.cpp to the project.
3. Add heist.h as an existing header file.
4. Copy all .txt files and the leader folder into the same working directory used by the program.
5. Set the working directory to the folder containing the text files (Project Properties > Debugging > Working Directory).
6. Build and run. The project uses standard C++11 features and does not require external libraries.

RUN WITH GCC
From this folder, run:
  g++ -std=c++11 main.cpp heist.cpp -o locker_heist
  ./locker_heist

IMPORTANT
- Keep the text files in the program's working directory. Keep scoreBoard.txt inside the leader folder.
- Replace the placeholder student/instructor details in about.txt.
- The game randomly selects one of the seven profiles at the start of each new game.
- The sample Cook word pair is SPAGHETI, matching the supplied sample data (not the alternative spelling SPAGHETTI).
- Review and test the source code and be prepared to explain every class and OOP concept during your viva.
