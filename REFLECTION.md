1. The [] trap. indexOf uses count and at. Say someone changed it to return index [name];.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to index .
If someone returned index_[name]; instead, the program would not notice that there is a missing name. The operator
[] will essentially quietly add the missing name to index_ with a default value of 0. This causes commands like a user
name such as Zed wouldn't return "Error: Zed is not in the network." anymore. It would treat it as vertex 0 and run
it instead. Not only that, but index_ would grow by a fake entry each time an invalid name is entered, which will throw
 off the "Names in index" stat and it will no longer match "People." It would also break load itself since my PERSON
check uses indexOf(name) !=-1 to catch duplicates, so looking up the first PERSON line it would insert that name and 
return 0. That makes it to where it looks like the person was already there twice.Checking with count and reading with
at prevents all of this because neither one would modify the map.

2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about addEdge and
   BFS.
The two shortest paths from Kai and Nia are 3 steps long, Kai->Jade->Milo->Nia and Kai->Luz->Milo->Nia.My program printed
Kai->Luz->Milo->Nia, this happened because addEdge inserts every new neighbor at the front of the adjacency chain. 
Since the file lists FRIENDS Jade and Kai before FRIENDS Kai and Luz, Kai's neighbor list ends up ordered as Luz first,
then Jade. BFS explores neighbors in chain order, so Luz is dequeued before Jade is, reaches Milo first, and sets itself
as Milo's parent. When Jade is eventually checked afterward, Milo's dist is already set, so Jade can't overwrite it.
If new neighbors were added at the back of the chain instead, Jade would be visited first and the path would go through
them.

3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.
BFS checks everyone that is in the immediate circle, so 1 friendship away, then everyone 2 friendships away, etc etc.
This guarantees that the first time it reaches someone, it has found the route with the fewest edges. DFS on the other
hand dives down a single path as deep as it can before backtracking so it just takes whichever path it happens to find
first rather than the shortest one. An example of this can be when thinking about a triangle of A, B, and C where all
three at friends. A DFS starting at A that visits B first and then goes from B to C would come out as A->B->C, which would
miss the direct step friendship of A->C that a BFS would find. 

4. Big O. With V people and E friendships, what is the Big O of one call to degreesOfSeparation?
   Your load looks up two names in index for every FRIENDS line. With P people and F friend-
   ships, what is the Big O of load on average? What would it be if every name landed in the
   same bucket?
One call to degreesOfSeparation is mostly about BFS, which checks every person once and walks through every friend 
chain once. That takes O(V + E). Setting up and deleting the arrays is O(V) and printing the path is at most O(V), so 
it will still be O(V + E). My load looks up two names in index_ for each FRIENDS line, and it does one lookup plus one 
insert for each PERSON line. Since the hash table lookups and inserts are O(1) on average, load is O(P + F) on average 
as well. addEdge also checks a chain in hasEdge, which is just O(degree) and it's pretty small.
If every name ended up in the same bucket, every single lookup would have to walk down one big chain of up to P names, 
which would make lookup O(P). Load would also be O(P^2 + F*P), which is the worst possible case for a hash table.

5. Double pointers. adj is a Node<int>**. In PA2, choices was a Scene<T>**. What is
   the same about them, and what is different? Why is adj sized to capacity and not to the
   number of friendships?
Both adj_, a double pointer to Node, and choices in PA 2, a double pointer to Scene, are arrays of pointers made on the 
heap. Each spot is either nullptr or it's pointing to something else on the heap, and you have to free the array with 
delete[] after freeing what each spot points to. The difference is just what they point to. In PA2 each spot points to one 
scene in the story, while in Graph each spot points to the start of a whole chain of neighbors, so there are extra nodes 
and ints to free too. adj_ is sized to capacity_ because every person has their own chain, even if they have zero friends. 
Having more friendships makes chains longer rather than creating more chains, and the array is created in the constructor 
before friendships are even read.

6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?
My network has 16 characters and 16 friendships. Ten of them are a big main group (Mark, Joseph, Lilly, Marcus, Luna, Jared, 
Annabel, Elliana, Ivan, and Jonnas). The other group consists of three (Nora, Theo, and Maria), and the last group is
a group of three (Sam, Chloe, and Leo).
I ran all three features on my new network. Degrees of separation came out to: Mark to Luna is 4 steps (Mark->Lilly->Marcus->
Jared->Luna), while Mark and Nora are not even connected. Friend suggestions: Mark gets Marcus (because of 2 mutual), while 
Ivan and Jonnas since each one of them has at least 1 mutual friend with Mark. Nora gets Maria with 1 mutual friend (Theo),
and Sam gets Leo with also 1 mutual friend (Chloe). Friend groups are 3 groups, sizes 10, 3, and 3.
What personally surprised me was the stats saying Joseph has most friends (3), even though Lilly, Marcus, and Jared 
also have 3 friends. Because it checks in order and stops when a new person isn't strictly greater, it only shows 
Joseph instead of noting who else is tied at 3. I was also slightly surprised at how a 
10-person group could still have fairly short hops between people. Hopping from Mark to Luna only took 4 hops due to 
friendships like Jonnas-Joseph and Ivan-Lilly cutting across the group.
Hash Report:
sdsu_network.txt:
Names: 17
Buckets: 29
Load factor: 0.586207
Bucket 2: ## Dani Ivan
Bucket 5: ## Ben Eli
Bucket 6: # Gus
Bucket 7: # Omar
Bucket 11: # Kai
Bucket 15: ## Hana Priya
Bucket 16: ### Fatima Jade Nia
Bucket 17: ## Ava Milo
Bucket 21: # Luz
Bucket 26: # Cruz
Bucket 27: # Quinn
Longest chain: 3

my_network.txt:
Names: 16
Buckets: 29
Load factor: 0.551724
Bucket 1: # Lilly
Bucket 2: # Ivan
Bucket 4: # Nora
Bucket 9: # Annabel
Bucket 10: # Mark
Bucket 11: ## Marcus Sam
Bucket 15: ## Theo Leo
Bucket 16: # Maria
Bucket 17: ## Joseph Jared
Bucket 23: ## Luna Elliana
Bucket 26: ## Jonnas Chloe
Longest chain: 2

For the experiment I made a copy of my_network file and kept adding PERSON lines one at a time and rerunning the program.
The bucket count stayed at 29 until I added the 30th name. The output was 29 names, 29 buckets, load factor 1.0, then 
after that it output 30 names, 59 buckets, load factor 0.508475. It took 14 extra PERSON lines before the bucket count 
actually changed. This is because once it was at 29 names and 29 buckets, the load factor was at 1.0. Once I added the 30th 
name it would tip it over and rehash, making it create another bucket array, almost double the original (59). This means 
that the previous names move to the new 59 bucket away, dropping the load factor down to 0.508 since there's 30 names spread 
over 59 buckets.