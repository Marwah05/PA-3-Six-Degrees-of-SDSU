1. The [] trap. indexOf uses count and at. Say someone changed it to return index [name];.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to index .
If someone returned index_[name]; instead, the program would not notice that there is a missing name. The operator
[] will essentially quietly add the missing name to index_with a default value of 0. This causes commands like a user
name such as Zed wouldn't return "Error: Zed is not in the network." anymore. It would treat it as vertex 0 and run
it instead. Not only that, but index_ would grow by a fake entry each time an invalid name is entered, which will throw
 off the "Name in index" stat and it will no longer match "People." It would also break load itself since my PERSON
check uses indexOf(name) !=-1 to catch duplicates, so looking up the first PERSON line it would insert that name and 
return 0. That makes it to where it looks like the person was already there twice.Checking with count and reading witH
at prevents all of this because neither one would modify the map.

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about addEdge and
   BFS.
The 
3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.
4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation?
   Your load looks up two names in index for every FRIENDS line. With P people and F friend-
   ships, what is the Big O of load on average? What would it be if every name landed in the
   same bucket?
5. Double pointers. adj is a Node<int>**. In PA2, choices was a Scene<T>**. What is
   the same about them, and what is different? Why is adj sized to capacity and not to the
   number of friendships?
6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?