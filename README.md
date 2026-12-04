# CIS-217 Assignment 5: Campus Graph Search with BFS and DFS
## Student 
Logan Ganesh
## Design
There wasn’t really an initial plan before I started coding, as I wasn’t really sure what would go into the graph. However, I was planning on using a loop in order to turn a pair into two neighbor entries. The thought that it might not work didn’t really occur to me and there was no back-up plan if it really didn’t work. Since a BFS queue was written and discussed in class, I knew what was going to be done for it. I knew it needed a seen vector, a queue, a parent vector, and that one or two loops were going to be needed. Due to a basic understanding of the BFS, I knew that a parent gets recorded when it gets processed, or when it gets pop’d off the queue. Due to my understand of depth first search, I knew that when the branch ends, the call will return to which ever parent has more neighbors that weren’t yet visited/processed.
The way I coded was to use the in-class assignment and change anything that was needed so it would work for this assignment. I used the BFS search given in the in-class assignment as well as what was given in order to build the graph. I changed very little from the original. Since the function in this assignment was more general it was rather easy to make the changes as a lot of things could be cut from the building graph part. For the BFS, there was one change that was made, and that was to code the rebuild route directly into the BFS function instead of passing it off to a different function. For building the graph, sorting was directly copied from the assignment, and for each loop used in my function was directly adapted from the in-class assignment. 

## How To Compile
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search

g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests

## How To Run
./campus_search

./student_tests
## Tests and Results
#	Case	                            Expected	        Actual
1	buildGraph: repeated/reversed edge	[2]                 match
2	buildGraph: ascending, once each	[0, 1]	            match
3	buildGraph: isolated vertex row	    row 3 = []	        match
4	Req. case 1 — BFS, campus, A→F	    [0, 2, 4, 5]	    match
5	Req. case 1 — DFS from A	        [0, 1, 3, 4, 2, 5]	match
6	Req. case 2 — BFS, C–E closed	    [0, 1, 3, 4, 5]	    match
7	Req. case 2 — DFS                   [0, 1, 3, 4, 5, 2]	match
8	Req. case 3 — BFS, E–F closed       [] (unreach.)	    match
9	Req. case 3 — DFS                   [0, 1, 3, 4, 2]	    match
10	Req. case 4 — BFS, A→A              [0]	                match
11	Req. case 4 — DFS                   [0, 1, 3, 4, 2, 5]	match
12	Own — BFS across components, 0→4    [] (unreach.)	    match
13	Own — DFS from 0, reachable only    [0, 1, 2]	        match
14	Searches leave graph unchanged      identical	        match

# validate.py Results
PASS campus adjacency lists
PASS BFS campus path
PASS DFS campus visit order
PASS BFS detour
PASS DFS detour
PASS sort, deduplicate, and retain isolated vertices
PASS unreachable goal
PASS start equals goal
PASS DFS from isolated vertex
PASS changed start and goal
PASS empty graph construction

## Analysis Questions

Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?
C remains ahead of D after B is processed because a queue was used in order to store and process. BFS enqueues the paths to a vertex. So, when A is processed, B and C are enqueued. Then, B gets processed and D gets enqueued behind C. A queue is FIFO, so C would get processed first, then D, then E. C becomes E’s parent and D never gets added to the list.

What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?
When is call for C and finds both of its neighbors marked, nothing happens and it goes back to whoever called C. In this case, it would go back to E. It would then continue to check E's neighbors. 

Give the time and auxiliary space bounds for your BFS and DFS, using V for vertices and E for edges. Account for visited state, the queue or recursive stack, and the returned vector.
BFS is O(V+E) while DFS is O(V+E). The auxiliary space would for both would be O(V). 

## Ai Use
I did use AI. I used a model called GLM-5.3. The AI was used to help me check for errors, help make the buildGraph function, and make main and student tests. I made sure to understand all of what the AI did in the tests as well as learning how to fix the errors that were in my code. When it helped me make the buildGraph function, it was mainly just one or two lines of code that made I forgot to add. A lot of the code that was used was from the in-class exercise, the AI wasn’t used all that much. The only function that wasn’t used previously was the depth first search. My understanding was that the code would be very similar to the code from the Binary Tree explorer. Preorder, inorder, and postorder are all depth first searches, so the coding of this one was rather easy. While I tend to not test while I code, when I wrote the searches I made sure to trace the code using a graph written on a pen and paper. While I can’t say that I learned about the depth first search in this project, I can say that this assignment really helped me in my understanding of graphs. The thing that helped this understanding the most was writing the breadth first search. 