# Welcome to My Mouse
***

## Task
The primary challenge is to parse a custom map file that defines a labyrinth and then find the single shortest path from an entry point to an exit point using a specific move priority (Up > Left > Right > Down). The program must also validate the map for correctness and handle any errors gracefully.

## Description
This project solves the labyrinth by implementing the Breadth-First Search (BFS) algorithm, which guarantees finding the shortest path in an unweighted grid. The map is parsed and stored using dynamically allocated memory for flexibility. Robust error checking is performed at every stage to ensure the input map is valid according to the specified rules.

## Installation
To compile the project and create the executable, simply run the make command in your terminal. This will generate the my_mouse program in the root directory. For a clean rebuild, you can use make re.

## Usage
To run the program, execute it from your terminal and provide the path to a valid map file as a single argument. For example: 
```
./my_mouse path/to/your/map_file.map
```

### The Core Team


<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
