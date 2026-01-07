// NOTE: I naturally write a lot, and a lot of comments. I wrote all the comments,
//       especially to explain my logic and code. I don't think too much comments
//       could hurt, right? 

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>

// Global variable to store debug. If 1, then frequencies and huffman codes are printed.
int debug = 0;

/*
   Source for creating a node: https://www.geeksforgeeks.org/how-to-create-a-linked-list-in-c/
   This struct is the foundation to make the huffman tree, as this is what each nodes would be.
   Think of this node as a bubble of a character that was read, that includes it's frequency, and
   character. Later on, this node would be used to combine with other nodes to be added to the
   huffman tree. The Node's will help to create the min heap priority queue.

   By the way, I used typedef so I don't have to keep writing "struct" when creating or calling
   the Node struct. Makes the code more easier to read and refactor in my opinion.
*/
typedef struct Node
{
   // Character such as "A"
   unsigned char character;

   // Character's frequency. If "A" had a frequency of 10,
   // and this node was "A", then this frequency would be 10.
   unsigned int frequency;

   // Left and right nodes. This is to build the Huffman tree (leave nodes). left and right
   // helps make parent nodes and the root node that you can traverse through.
   struct Node *leftNode;
   struct Node *rightNode;
} Node;

// Source: https://www.geeksforgeeks.org/how-to-create-a-linked-list-in-c/
// Helper function that easily makes the node struct (above) by initializing the Node using malloc,
// and by setting its values (character, frequency, and left and right nodes).
Node *createNode(char character, unsigned int frequency)
{
   // Initializes the node
   Node *newNode = (Node *)malloc(sizeof(Node));

   // Sets the values for the new node
   newNode->character = character;
   newNode->frequency = frequency;

   // First time a node is created, left and right nodes has to be set to NULL. These can
   // be updated later by setting node->left = ... and node->right = ...
   newNode->leftNode = NULL;
   newNode->rightNode = NULL;

   return newNode;
}

/* 
   Although this could have easily been written inside of other functions,
   I think it looks better if I write the swap function anyways. It's good practice
   that's commonly used by everyone anyways.

   Update: After trying to include this swap code inside the min heapify function,
   I kept getting errors, so yeah, it really is much better to keep this swapNodes function.
   So I don't have to keep worrying about errors from the compiler.
*/
void swapNodes(Node **NodeOne, Node **NodeTwo)
{
   Node *tempNode = *NodeOne;
   *NodeOne = *NodeTwo;
   *NodeTwo = tempNode;
}

// ***** CREATING MIN HEAP SECTION. A MIN HEAP IS VERY IMPORTANT FOR HUFFMAN CODING SINCE A PRIORITY QUEUE IS HIGHLY RECOMMENDED ***
// SOURCE FOR MIN HEAP: https://www.geeksforgeeks.org/c-program-to-implement-min-heap/

/* 
   NOTE: Some structure of the heap are mostly implemented in a similar way, such as needing a size, capacity
   function to extract the min or max node, and an insert function. That is why my min heap code may look similar to other
   min heap codes, because most min heaps require similar structure.

   Once again, typedef is used for simplicity sake, so I do not have to keep writing "struct" when calling
   "MinHeap".
*/
typedef struct MinHeap
{
   // Size of the min heap
   int size;

   // Max capacity of the minheap
   int capacity;

   // Stores the Nodes created earlier
   Node **array;
} MinHeap;

// Helper function to create the MinHeap. Basically initializes it.
MinHeap *createMinHeap(int capacity)
{

   // Initializations
   MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));

   minHeap->size = 0;
   minHeap->capacity = capacity;
   minHeap->array = (Node **)malloc(capacity * sizeof(Node *));

   return minHeap;
}


// This function is necessary to maintain heap properties.
// This structure is a common way to implement heapify. These are simply
// formulas I have to use for heaps.
void minHeapify(MinHeap *minHeap, int index)
{
   int heapSize = minHeap->size;

   // Formulas for heap indexes.

   // Left child node of the parent node. The parent node is the node at index.
   int leftNode = 2 * index + 1;

   // right child node of the parent.
   int rightNode = 2 * index + 2;

   // parent node. For min heaps, one of the property is that the parent nodes
   // HAS to be smaller than or equal to it's child nodes. The parent node
   // is index.
   int parentNode = index;

   // Before I had local variables such as leftFrequency = minHeap->array[left]->frequency
   // to make this look more clean, but using those local variables cause a segmentation
   // fault. Thus, I just kept these codes like this.

   // Checks if the left child node is smaller than the parent node. If so, that means the parent node
   // is breaking the min heap property.
   if (leftNode < heapSize && minHeap->array[leftNode]->frequency < minHeap->array[parentNode]->frequency)
   {
      parentNode = leftNode;
   }

   // Checks if the right child node is smaller than the parent node. If so, that means the parent node
   // is beraking the min heap property.
   if (rightNode < heapSize && minHeap->array[rightNode]->frequency < minHeap->array[parentNode]->frequency)
   {
      parentNode = rightNode;
   }

   // If the parent node is not equal to index (which it was set to before), that means the parent node
   // broke the min heap property. Thus, the parent node and the smaller child node should be swapped.
   // Afterwards, heapify should be called to maintain the heap property.
   if (parentNode != index)
   {

      // After the nodes are swapped, the min heap will be heapified to make sure
      // every node maintains the heap property.
      swapNodes(&minHeap->array[parentNode], &minHeap->array[index]);
      minHeapify(minHeap, parentNode);
   }
}

// Gets the node with the minimum frequency from the minHeap. Think of this as the pop
// function for a stack, or a dequeue function for a queue.
Node *extractMin(MinHeap *minHeap)
{
   Node *minNode = minHeap->array[0];
   int size = minHeap->size - 1;

   // minHeap->array[0] is the minimum node being removed, so to remove it, I'm setting this node
   // to a different node. To return the minimum node, it was stored under *minNode, which will be
   // returned at the end of this function.
   minHeap->array[0] = minHeap->array[size];

   // After the node is extracted, the size of the min heap has to be decremented.
   minHeap->size -= 1;

   // The min heap is heapified to maintain it's min heap properties.
   minHeapify(minHeap, 0);

   return minNode;
}

// Inserts a node into the minHeap. Think of this as the add function for a stack,
// or a insert function for a queue.
void insertMinHeap(MinHeap *minHeap, Node *node)
{
   int i = minHeap->size;

   // To add a new node to this min heap, the min heap size has to be incremented
   // before hand for there to be enough space to add the extra node.
   minHeap->size += 1;

   // Formula that I simply have to use from the source provided earlir (creating Heap 
   // section source comment)
   // For convenience, this is the source: https://www.geeksforgeeks.org/c-program-to-implement-min-heap/
   while (i && node->frequency < minHeap->array[(i - 1) / 2]->frequency)
   {
      minHeap->array[i] = minHeap->array[(i - 1) / 2];
      i = (i - 1) / 2;
   }
   minHeap->array[i] = node;
   
   // I'm pretty sure I have to heapify after inserting nodes, but after having my code break
   // so often, so far, it works without having to heapify after insertion?
}

// *** SOURCE FOR HEAP SECTION ENDS ***

/*
   Now that we have the minHeap created, we can finally build the huffman tree.
   The logic is simple, we use the minHeap by getting the two smallest nodes (which is easy to do
   given we have a minHeap), and combine their frequencies. A new node will be created where the
   two small nodes will be the left and right node of the new node. The new node frequency will be the
   sum of the two small nodes. This function will be recursive so this keeps happening until we have only
   one node: the root node.

   SOURCE: https://www.youtube.com/watch?v=B3y0RsVCyrw. I watched this video which gave me a good understanding
           of how to build the huffman tree.
   ADDITIONAL SOURCE: https://www.geeksforgeeks.org/huffman-coding-in-c/
*/
Node *buildHuffmanTree(int *frequencyArr)
{
   // 256 is used as the size to contain all the ASCII characters.
   MinHeap *minHeap = createMinHeap(256);

   // Creates nodes for all characters that have frequencies greater than zero.
   for (int i = 0; i < 256; i++)
   {
      if (frequencyArr[i] > 0)
      {
         // Creates the new node and inserts it into the heap.
         insertMinHeap(minHeap, createNode((char)i, frequencyArr[i]));
      }
   }

   /*
      Now that we have all the nodes created, we can create the huffman tree
      by getting the two smallest nodes, combinign them, and adding them to the heap again.
      Then we will heapify to maintain the min heap property. 
   
      The min heap strategy makes this
      so much easier than using a non priority queue method (at least for me), since it takes
      care of letting us keep getting the smallest two nodes.
   */
   while (minHeap->size > 1)
   {
      // left node
      Node *leftNode = extractMin(minHeap);

      // right node
      Node *rightNode = extractMin(minHeap);

      /*
         Heapify is called automatically when extractMin is called. When the two smallest nodes
         are extracted, the heap already heapified to be ready to give the next two smallest nodes.

         This is the new node with the two smallest nodes combined. The character is set to
         '\0' because this parent node does not have a character, it simply is the node with
         the sum of the two smallest node's frequencies and contains the smallest nodes as
         the left and right nodes.
      */
      Node *newNode = createNode('\0', leftNode->frequency + rightNode->frequency);

      // Sets the parent's node left and right to the two smallest nodes.
      newNode->leftNode = leftNode;
      newNode->rightNode = rightNode;

      // Inserts this new node into the heap.
      insertMinHeap(minHeap, newNode);
   }

   // Now there is only one node: the root node. The heap will also be heapified.
   return extractMin(minHeap);
}

// SOURCE: https://www.w3schools.com/dsa/dsa_ref_huffman_coding.php
void buildHuffmanCodes(Node *root, char *code, int depth, char codes[256][256])
{
   // Corner case: If there is no root node, that means there is no huffman tree in general.
   // Nothing can be done here.
   if (!root)
      return;

   if (root->leftNode)
   {
      // This will traverse the huffman tree on the left. Because we are traversing on the left,
      // we add 0 for the huffman code. We then recursivelly call generateHuffmanCodes for the
      // left nodes.
      code[depth] = '0';

      // depth + 1 is self-explanatory, but just in case someone does not understand,
      // as we traverse down the tree, the depth has to be increased.
      buildHuffmanCodes(root->leftNode, code, depth + 1, codes);
   }

   if (root->rightNode)
   {
      // This will traverse the tree on the right. Because we are traversing on the right,
      // we add 0 for the huffman code. We then recursivelly call generateHuffmanCodes for the
      // right nodes.
      code[depth] = '1';
      buildHuffmanCodes(root->rightNode, code, depth + 1, codes);
   }

   // If the node's left and right node is NULL, that means this is a LEAF node.
   // That means this node contains a character. We can get the huffman code for this node.
   if (!root->leftNode && !root->rightNode)
   {
      code[depth] = '\0';

      // Copies the huffman code from the code array to the codes 2D array.
      strcpy(codes[(unsigned char)root->character], code);

      // Prints each node's character, frequency, and huffman code ONLY
      // if the -d command was used.
      if (debug)
      {
         if (root->character == ' ')
            printf("SPACE\t%d\t%s\n", root->frequency, code);
         else if (root->character == '\n')
            printf("LF\t%d\t%s\n", root->frequency, code);
         else
            printf("%c\t%d\t%s\n", root->character, root->frequency, code);
      }
      return;
   }
}

// Now that we have the huffman codes of each character stored in the codes array,
// we will read the input file, and for each character, we get the huffman code using the
// codes array, and then encode the huffman code onto the output file.
void buildOutput(FILE *input, FILE *output, char codes[256][256])
{
   // character
   unsigned char character;

   /*
      The buffer temporarily stores the bits of huffman codes.
      The buffer is necessary because we have to write bytes to the output file
      (8 bits), but not every huffman codes are 8 bits. Some huffman codes may be "0",
      while some may be "100". That is why the buffer is used.
   */
   unsigned char buffer = 0;
   int bitCount = 0;

   // We are re-reading the input file from the start again.
   while (fread(&character, 1, 1, input))
   {
      // Huffman code for the current character we just read.
      char *code = codes[character];

      /* 
         We are looping through each bits of the huffman code. Think of it this way, if
         the huffman code was "101", then code[0] would be "1", code[1] would
         be "0", and code[2] would be "1". Each digit of the huffman code is stored
         in a different index of the code array, which is why we have to use a while loop
         to get the individual bits of the huffman code.
      */
      for (int i = 0; code[i] != '\0'; i++)
      {
         // buffer << 1 shifts bits to the left, creating space for
         // a new bit.

         // code[i] - '0' converts the number in code[i] to the int version.

         // | adds the converted code[i] bit to the buffer.

         // I found information on these operators from the professor's huffman slides.
         // Additional source: https://www.geeksforgeeks.org/operators-in-c/
         buffer = (buffer << 1) | (code[i] - '0');

         // If we are still looping, we already know we obviously got a bit, thus
         // the bit count should be incremented.
         bitCount++;

         /* 
            The project said to only write once the bit count is eight. So, I check
            if the bit count is eight before writing the byte. buffer basically IS
            the byte, and after the byte is written, bitCount and buffer should be reset
            to zero to restart the process.
         */
         if (bitCount == 8)
         {
            fwrite(&buffer, 1, 1, output);
            bitCount = 0;
            buffer = 0;
         }
      }
   }

   /* 
      After the while loops, we may run into a situation where on the last second while loop, we
      got some bit counts for a huffman code, but the bit count did not reach 8. In that case,
      we have remaining bits we need to deal with. In this case, we'll just write it to the output
      file regardless of the bit count not being 8.
   */
   if (bitCount > 0)
   {
      /* 
         To write the last byte to the buffer, there still needs to be 8 bits. But if bitCount is
         less than 8, what do we do?

         The solution is to shift the remaining bitCount bits to the left, while the extra bits
         will be set to zero. This way we write the remaining bits as a byte to the output.

         <<= is the operator used to shift bits to the left, while (8 - bitCount) tells how much
         we should shift the bits to the left.

         I found the information from the professor's huffman slides.
         Additional source: https://www.geeksforgeeks.org/operators-in-c/
      */
      buffer <<= (8 - bitCount);
      fwrite(&buffer, 1, 1, output);
   }
}

// Source: https://www.geeksforgeeks.org/c-program-to-read-contents-of-whole-file/#4-read-a-file-in-c-using-fread
void frequencyCount(FILE *input, char *inputFile, int *frequencyArr)
{
   // unsigned character.
   unsigned char character;

   // Prints the total bytes of the file characters.
   int totalFrequency = 0;

   // Stores character frequency by using character as the index in frequencyArr.
   // Not going to lie, I forgot why I put 1 twice in fread. But it works, so I'll leave it.
   while (fread(&character, 1, 1, input))
   {
      /* 
         Since character is a char, even though frequencyArr is an int, what will happen is
         character will be used as an int index of where to store the character's frequency. An example
         will help.

         For example, during fread, if it reads the character "A", character will equal to A.
         Then, when character is used inside frequencyArr, instead of "A", 65 will be used since
         that is the ASCII for char "A". Thus, at index 65, the frequency of "A" will be stored.
         This makes sense since each index, such as 65, will be the character, while frequencyArr[c]
         will be the frequency of that character.
      */
      frequencyArr[character]++;
   }

   // Prints total bytes of the input file ONLY IF -d command was used.
   if (debug == 1)
   {
      for (int i = 0; i < 256; i++)
      {
         // This checks if the character's frequency is greater than zero.
         // i is the character, frequencyArr[i] is the frequency of that character.
         if (frequencyArr[i] > 0)
         {
            totalFrequency += frequencyArr[i];
         }
      }
      // Source: https://www.geeksforgeeks.org/format-specifiers-in-c/
      printf("%s length %d bytes", inputFile, totalFrequency);
   }
}

// argc is argument counter, argv is an array of strings.
int main(int argc, char **argv)
{
   // inputFile and outputFile stores optarg in the getopt while loop
   char *inputFile = NULL;
   char *outputFile = NULL;

   // Source: https://www.w3schools.com/c/c_files_read.php
   // Stores the actual input and output files.
   FILE *input = NULL;
   FILE *output = NULL;

   // Will be used in the getopt while loop
   int option;

   // 256 is the amounts of characters available to check their frequencies.
   // frequencyArr is set to 0. Otherwise, it prints the frequencies of all characters
   // in an random way.
   int frequencyArr[256] = {0};

   /* 
      The row's store the character's by using char's to reference the character's
      ASCII number (to be used as the index for the row), while the column wills store
      the huffman code of that character. So, for char "A", the ASCII of that char is 65,
      so if I wanted to get the huffman code of "A", I would do codes[65] which would
      give me the huffman code of char "A".
   */
   char codes[256][256] = {0};

   // Source for getopt: https://www.youtube.com/watch?v=SjyR74lbZOc
   //                    https://thelinuxcode.com/getopt-3-c-function/
   //                    https://www.gnu.org/software/libc/manual/html_node/Example-of-Getopt.html

   // d uses :: to make it optional when running the executable.

   while ((option = getopt(argc, argv, "d::i:o:")) != -1)
   {
      switch (option)
      {
      // debug mode (optional)
      case 'd':
         debug = 1;
         break;

      // input file
      case 'i':
         // optarg is how getopt works with input and output files.
         inputFile = optarg;
         break;

      // output file
      case 'o':
         outputFile = optarg;
         break;

         // In case there are no options given
         //  default:
         //     printf("Format: -d (optional) -i output.txt -o output.out\n");
         //     printf("test");
         //     defaultInput = 1;
         //     return EXIT_FAILURE;
      }
   }

   // My logic here is that if inputFile is NULL, that means inside the getopt
   // while loop, -i was not used. Thus, the default should be completeShakespeare.txt
   if (inputFile == NULL)
   {
      inputFile = "completeShakespeare.txt";
   }

   // Same logic applies to the output file
   if (outputFile == NULL)
   {
      outputFile = "huffman.out";
   }

   /* 
      There's two options: "r" and "rb". "r" is for reading,
      "rb" is for reading binary. I chose "rb" to keep the reading
      as accurate as possible. I could be wrong about this though, I did
      not test "r".

      Source: https://www.geeksforgeeks.org/c-program-to-read-contents-of-whole-file/
   */
   input = fopen(inputFile, "rb");
   output = fopen(outputFile, "wb");

   // Even after opening the inputFile, if input is still NULL, that means there is
   // an error
   if (input == NULL)
   {
      printf("can't open -i\n");
      return EXIT_FAILURE;
   }

   if (output == NULL)
   {
      printf("can't open -o\n");
      return EXIT_FAILURE;
   }

   frequencyCount(input, inputFile, frequencyArr);

   // frequencyArr after buildHuffmanTree only contains one element,
   // which is frequencyArr[0] which is the root node of the huffman tree.
   // From here on out, root IS the huffman tree.
   Node *root = buildHuffmanTree(frequencyArr);

   /* 
      tempCode will store one huffman code. Remember strings are
      still an array of characters. char here, will basically store the
      huffman code by setting each index of the array to either "0" or "1".
      The size is 256 since that is the max the huffman code can be for a single
      character.
   */
   char tempCode[256];
   printf("\n");

   // printf("Huffman Codes: \n");
   buildHuffmanCodes(root, tempCode, 0, codes);

   /* 
      I am not exactly sure if the if statement was necessary or not,
      but I included it because what if the input file was passed successfully,
      but there is no output file to be used to appropriately store the huffman codes?
   
      That would cause a segmentation fault (this error happened to be before in testing
      the command arguments). Thus, I included this safety check just in case to avoid
      that segementation fault.
   */
   if (output != NULL)
   {
      /* 
         The input file is at the end because of frequencyCount. We need input
         to be at the front again so we can read it from the start again.
         That is why rewind is used.

         Source: https://www.linuxquestions.org/questions/programming-9/c-how-do-i-return-to-the-beginning-of-a-file-i%27m-reading-850571/
      */
      rewind(input);

      // Now that we have the huffman codes of each character stored in the codes array,
      // we will read the input file, and for each character, we get the huffman code using the
      // codes array, and then encode the huffman code onto the output file.
      buildOutput(input, output, codes);
   }

   // Source: https://www.w3schools.com/c/c_files_read.php
   // fclose is necessary to remove unused/free pointers.
   fclose(input);
   fclose(output);

   return 0;
}