# ESE 124 Professional Portfolio

## About me

My name is Sebastian Sola, and I'm interested in expanding my coding skills to improve my capabilities with microcontrollers

## Final Project

**What it does:** It loads a grid maze from a text file and finds a path from the start, S, to an exit E, using BFS or DFS, and can compare the two. It also has a 60-second play mode where you move through the maze and collect points as you go through.

**What I did:** I built a Queue (a circular array) and a Stack (an array) that double in size when full, and used them for BFS and DFS in a single search function where the only difference is the container. I tested it with the course autograder (23/23 checks) and with unit tests run by GitHub Actions, plus an AddressSanitizer run with zero memory errors and leaks.

**What I learned:** Choosing the right data structure is important. Swapping the Queue for a Stack in the same loop turns BFS into DFS: on the m_2 loops maze both took 18 steps, but BFS found a 9-move path and DFS a 17-move path, because a queue takes cells out in order of their distance from the start.

**How to run it:** Needs a C compiler and make (Linux, Mac, WSL or GitHub Codespaces). The input mazes are in mazes/.
