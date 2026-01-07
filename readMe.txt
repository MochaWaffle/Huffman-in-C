NOTE: "-" means that is what happened chronologically (in order in real life).
NOTE: I naturally write a lot, and a lot of comments. I wrote all the comments,
      especially to explain my logic and code. I don't think too much comments
      could hurt, right? 

📅 2/10/25 📅
- Created proj1 directory and readMe.txt file
- Created huffman.c file, Makefile
- Wrote a hello world function in huffman.c to test Makefile
- Makefile successfully complies huffman.c

📅 2/12/2025 📅
- Included <stdio.h>, <getopt.h>, and <string.h> libraries
- Included getopt code to read arguments and open the file. Still need to count the frequencies of characters.
- Included sources for code added today.
- Added frequency function that counts the frequencies of characters.
- Included source for the frequency function: frequencyCount.
- Fixed frequencyCount function bug (debug was set to 1, instead of equal to 1)
- Added input.txt file to test if frequencyCount function and the main functino works.

- 🎉 SUCCESS 🥳: PART 1 COMPLETED. Main function and frequencyCount function works. 
- 🎉 SUCESSS 🥳: PART 2 COMPLETED. 
           - Included: struct Node class (foundation)
           - Included: createNode helper function (to create nodes)
           - Included: compareNodes helper function (for quicksort)
           - Included: buildHuffmanTree (loops through an array containing the nodes
                       with their characters and frequencies, uses quicksort to easily find
                       the two nodes with the lowest frequencies, combines them, and repeats
                       the process until the node array only has one node: the root node.
                       This one root node **IS** the Huffman Tree) .
           - TEST: 
                Input: In input.txt, I used "one two three four."
                Output (PART 1 CHECK): 🎊 CONFIRMS WORKS 🎊
                        Char frequency:
                        ' ' (32): 3
                        '.' (46): 1
                        'e' (101): 3
                        'f' (102): 1
                        'h' (104): 1
                        'n' (110): 1
                        'o' (111): 3
                        'r' (114): 2
                        't' (116): 2
                        'u' (117): 1
                        'w' (119): 1 
                Output (PART 2 CHECK): 🎊 CONFIRMS WORKS 🎊
                        Frequency Sum: 2
                        Frequency Sum: 2
                        Frequency Sum: 2
                        Frequency Sum: 4
                        Frequency Sum: 4
                        Frequency Sum: 4
                        Frequency Sum: 6
                        Frequency Sum: 8
                        Frequency Sum: 8
                        Frequency Sum: 16
- HOURS SPENT: ~7-8 hours today.

📅 2/17/2025 📅
- Tried to complete part 3, but it would not work. I realized part 2 is wrong too.
- I understand the concept of Huffman and how to code it, but the hard part is creating the tree.
- I know I have to use a priority queue, such as a min heap. I was going to use quicksort, but that doesn't seem better than a min heap
- Planning on deleting my part 2 code and starting again by using a heap this time.
SOURCES:
Source for creating a node: https://www.geeksforgeeks.org/how-to-create-a-linked-list-in-c/
Source: https://www.geeksforgeeks.org/how-to-create-a-linked-list-in-c/
SOURCE FOR MIN HEAP: https://www.geeksforgeeks.org/c-program-to-implement-min-heap/
Source: https://www.geeksforgeeks.org/c-program-to-read-contents-of-whole-file/#4-read-a-file-in-c-using-fread
Source: https://www.w3schools.com/c/c_files_read.php
Source for getopt: https://www.youtube.com/watch?v=SjyR74lbZOc
    //                    https://thelinuxcode.com/getopt-3-c-function/
    //                    https://www.gnu.org/software/libc/manual/html_node/Example-of-Getopt.html
Source: https://www.geeksforgeeks.org/c-program-to-read-contents-of-whole-file/
Source: https://www.w3schools.com/c/c_files_read.php


📅 2/19/2025 📅
- I got my huffman code to work using a min heap
- Problem: the output is not the same as the professor. I've tried everything
- I've tried modifying my heapify (such as what to do if there are nodes with same frequency),
  and nothing works. No matter what, I just can't get the output to be the same as hers. I give up
  for today. I've been working on this for hours and no progress. I can't even do the last step because
  it won't be the same as the expected output since the huffman code is different. At least the tree
  structure is correct though.
- I just tested my code for completeShakespeare, and.... it works??? It looks very similar to the professor's output 😌
- So for now, it looks like my huffman code works for completeShakespeare
- TO DO: Work on the last step (buffer and the output file)

📅 2/20/2025 📅
- Make the program compatible with command arguments.
- Set default commands to -i completeShakespeare.txt and -o huffman.out
- Prints total bytes for input text file when debug is on.
- Prints name of the input file when debug is on.
- Added source: https://www.geeksforgeeks.org/format-specifiers-in-c/
- TO DO:
        ✔️ Encode Huffman code and pass the diff test
        ❌ Refactor
        ❌ Update/Add Comments
        ❌ Add sources?

📅 2/21/2025 📅
- TO DO:
        ✔️ Encode Huffman code and pass the diff test
        ✔️ Refactor
        ✔️ Update/Add Comments
        ✔️ Missing sources?
- Added additional comments to explain my logic.
- Added additional sources.
- 🎉 SUCCESS 🥳: PART 1 COMPLETED. Main function and frequencyCount function works. 
- 🎉 SUCESSS 🥳: PART 2 COMPLETED. Huffman tree is successfully built.
- 🎉 SUCCESS 🥳: PART 3 COMPLETED. Huffman codes successfully collected.
                                    Each character's frequency and huffman codes
                                    is successfully printed.
                                    -d output for completeShakespeare.txt is the same
                                    as the professor's completeShakespeare.txt output. 
- 🎉 SUCESSS 🥳: PART 4 COMPLETED. diff finds no difference between my huffman.out and professors
                                    huffman.out
*** SOURCES ***
- Source to read files: https://www.geeksforgeeks.org/c-program-to-read-contents-of-whole-file/#4-read-a-file-in-c-using-fread
                        https://www.w3schools.com/c/c_files_read.php
                        https://www.geeksforgeeks.org/c-program-to-read-contents-of-whole-file/
- Source for getopt: https://www.youtube.com/watch?v=SjyR74lbZOc
                     https://thelinuxcode.com/getopt-3-c-function/
                     https://www.gnu.org/software/libc/manual/html_node/Example-of-Getopt.html
- Source for C format specifiers: https://www.geeksforgeeks.org/format-specifiers-in-c/
- Source for creating a node: https://www.geeksforgeeks.org/how-to-create-a-linked-list-in-c/
- SOURCE FOR MIN HEAP: https://www.geeksforgeeks.org/c-program-to-implement-min-heap/
- Source for huffman tree: https://www.youtube.com/watch?v=B3y0RsVCyrw.
                           https://www.geeksforgeeks.org/huffman-coding-in-c/
- Source for building huffman codes: https://www.w3schools.com/dsa/dsa_ref_huffman_coding.php
- Source for rewind input file: https://www.linuxquestions.org/questions/programming-9/c-how-do-i-return-to-the-beginning-of-a-file-i%27m-reading-850571/
- Source for C operators: https://www.geeksforgeeks.org/operators-in-c/
