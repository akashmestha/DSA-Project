#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEYWORD_LENGTH 100
#define MAX_REVIEW_LENGTH 1000
#define REVIEW_HASH_TABLE_SIZE 1000

// Structure definition for a node in the binary search tree
typedef struct Node {
    char keyword[MAX_KEYWORD_LENGTH];
    int sentiment;
    struct Node* left;
    struct Node* right;
} Node;

// Structure definition for a linked list node to store reviews
typedef struct ReviewNode {
    char* productName;
    char* reviewText;
    int sentimentScore;  // New field to store sentiment score
    struct ReviewNode* next;
} ReviewNode;


// Structure definition for a hash table node to store reviews
typedef struct ReviewHashNode {
    char* productName;
    char* reviewText;
    struct ReviewHashNode* next;
} ReviewHashNode;

// Hash table array to store pointers to the head of each linked list for reviews
ReviewHashNode* reviewHashTable[REVIEW_HASH_TABLE_SIZE];

// Function prototypes
Node* createNode(char* keyword, int sentiment);
Node* insert(Node* root, char* keyword, int sentiment);
int search(Node* root, char* keyword);
void toLowercase(char* str);
void tokenizeAndSearch(Node* root, char* input, int* totalSentiment, int* count);
void addReview(ReviewNode** head, char* productName, char* reviewText,Node* keywordTree);
void displayReviewsByProduct(ReviewNode* head, char* productName,Node* keywordTree);
void cleanupTree(Node* root);
void cleanupReviews(ReviewNode* head);
void assignFeedback(int sentiment);
void stemWord(char* word);
void expandLexicon(Node** root);
void generateBarChart(int positiveCount, int negativeCount, int neutralCount);
void addToReviewHashTable(char* productName, char* reviewText);
ReviewHashNode* searchInReviewHashTable(char* productName);
void removeNewline(char* str);
char* concatenateReviews(ReviewHashNode* reviewNode);

// Function to generate a simple bar chart for sentiment distribution
void generateBarChart(int positiveCount, int negativeCount, int neutralCount) {
    int maxCount = positiveCount > negativeCount ? (positiveCount > neutralCount ? positiveCount : neutralCount) : (negativeCount > neutralCount ? negativeCount : neutralCount);

    printf("Sentiment Distribution:\n");
    printf("Positive: ");
    for (int i = 0; i < (positiveCount * 50) / maxCount; i++) {
        printf("*");
    }
    printf(" (%d)\n", positiveCount);

    printf("Negative: ");
    for (int i = 0; i < (negativeCount * 50) / maxCount; i++) {
        printf("*");
    }
    printf(" (%d)\n", negativeCount);

    printf("Neutral: ");
    for (int i = 0; i < (neutralCount * 50) / maxCount; i++) {
        printf("*");
    }
    printf(" (%d)\n", neutralCount);
}

// Function to create a new node for the binary search tree
Node* createNode(char* keyword, int sentiment) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode != NULL) {
        strcpy(newNode->keyword, keyword);
        newNode->sentiment = sentiment;
        newNode->left = NULL;
        newNode->right = NULL;
    }
    return newNode;
}

// Function to insert a keyword with its sentiment into the binary search tree
Node* insert(Node* root, char* keyword, int sentiment) {
    if (root == NULL) {
        return createNode(keyword, sentiment);
    }

    int compare = strcasecmp(keyword, root->keyword);
    if (compare < 0) {
        root->left = insert(root->left, keyword, sentiment);
    } else if (compare > 0) {
        root->right = insert(root->right, keyword, sentiment);
    }
    return root;
}

// Function to search for a keyword in the binary search tree and return its sentiment
int search(Node* root, char* keyword) {
    if (root == NULL) {
        return 0;
    }

    int compare = strcasecmp(keyword, root->keyword);
    if (compare == 0) {
        return root->sentiment;
    } else if (compare < 0) {
        return search(root->left, keyword);
    } else {
        return search(root->right, keyword);
    }
}

// Function to convert a string to lowercase
void toLowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to tokenize a review, search for sentiment keywords, and calculate total sentiment
void tokenizeAndSearch(Node* root, char* input, int* totalSentiment, int* count) {
    char* token = strtok(input, " .,!?"); // Add a space before the punctuation marks to separate them from words

    while (token != NULL) {
        char stemmedToken[MAX_KEYWORD_LENGTH];
        strcpy(stemmedToken, token);
        stemWord(stemmedToken); // Stem the token
        toLowercase(stemmedToken);
        int sentiment = search(root, stemmedToken); // Search for stemmed token
        if (sentiment != 0) {
            *totalSentiment += sentiment;
        }
        (*count)++;
        token = strtok(NULL, " .,!?");
    }
}

float calculateAverageSentiment(ReviewNode* head) {
    int totalSentiment = 0;
    int count = 0;

    while (head != NULL) {
        totalSentiment += head->sentimentScore;
        count++;
        head = head->next;
    }

    return count > 0 ? (float)totalSentiment / count : 0;
}


// Function to add a review to the linked list of reviews
void addReview(ReviewNode** head, char* productName, char* reviewText, Node* keywordTree) {
    ReviewNode* current = *head;

    int totalSentiment = 0;
    int count = 0;
    tokenizeAndSearch(keywordTree, reviewText, &totalSentiment, &count);
    int sentimentScore = count > 0 ? totalSentiment / count : 0;  // Calculate sentiment score

    while (current != NULL) {
        if (strcasecmp(current->productName, productName) == 0) {
            // Append review to existing reviews
            char* newReviewText = (char*)malloc(strlen(current->reviewText) + strlen(reviewText) + 3);
            sprintf(newReviewText, "%s\n%s", current->reviewText, reviewText);
            free(current->reviewText);
            current->reviewText = newReviewText;
            current->sentimentScore = sentimentScore;  // Update sentiment score for existing review
            return;
        }
        current = current->next;
    }

    // If the product doesn't exist in the list, add it
    ReviewNode* newReview = (ReviewNode*)malloc(sizeof(ReviewNode));
    if (newReview != NULL) {
        newReview->productName = strdup(productName);
        newReview->reviewText = strdup(reviewText);
        newReview->sentimentScore = sentimentScore;  // Store sentiment score for new review
        newReview->next = *head;
        *head = newReview;
    }
}


// Function to display reviews for a specific product
void displayReviewsByProduct(ReviewNode* head, char* productName, Node* keywordTree) {
    printf("Searching for reviews of product: %s\n", productName);

    int totalSentiment = 0;
    int count = 0;
    int positiveCount = 0;
    int negativeCount = 0;

    while (head != NULL) {
        if (strcasecmp(head->productName, productName) == 0) {
            printf("- Product: %s\n  Reviews:\n", head->productName);

            char* token = strtok(head->reviewText, " .,!?\n");
            while (token != NULL) {
                toLowercase(token);
                printf("%s ", token);
                int sentiment = head->sentimentScore;  // Get sentiment score from the review node
                if (sentiment > 0) {
                    printf("(Positive)\n");
                    positiveCount++;
                } else if (sentiment < 0) {
                    printf("(Negative)\n");
                    negativeCount++;
                } else {
                    printf("(Neutral)\n");
                }

                totalSentiment += sentiment;
                count++;

                token = strtok(NULL, " .,!?\n");
            }
            printf("\n");
        }
        head = head->next;
    }

    if (count > 0) {
        float averageSentiment = (float)totalSentiment / count;  // Calculate average sentiment
        
        if (averageSentiment > 0) {
            printf("Average sentiment: Positive\n");
        } else if (averageSentiment < 0) {
            printf("Average sentiment: Negative\n");
        } else {
            printf("Average sentiment: Neutral\n");
        }
    } else {
        printf("No reviews found for product '%s'.\n", productName);
    }
}




// Helper function to concatenate reviews in a hash table linked list
char* concatenateReviews(ReviewHashNode* reviewNode) {
    if (reviewNode == NULL) {
        return NULL;
    }

    int totalLength = 1; // For the null terminator
    ReviewHashNode* current = reviewNode;
    while (current != NULL) {
        totalLength += strlen(current->reviewText) + 1; // +1 for the newline character
        current = current->next;
    }

    char* reviews = (char*)malloc(totalLength * sizeof(char));
    if (reviews == NULL) {
        return NULL;
    }

    current = reviewNode;
    char* reviewPtr = reviews;
    while (current != NULL) {
        strcpy(reviewPtr, current->reviewText);
        reviewPtr += strlen(current->reviewText);
        *reviewPtr++ = '\n';
        current = current->next;
    }
    *reviewPtr = '\0';

    return reviews;
}

// Function to clean up memory allocated for the binary search tree
void cleanupReviewHashNode(ReviewHashNode* node) {
    free(node->productName);
    free(node->reviewText);
    free(node);
}

void cleanupReviewNode(ReviewNode* node) {
    free(node->productName);
    free(node->reviewText);
    free(node);
}

void cleanupReviewHashTable() {
    for (int i = 0; i < REVIEW_HASH_TABLE_SIZE; i++) {
        ReviewHashNode* current = reviewHashTable[i];
        while (current != NULL) {
            ReviewHashNode* temp = current;
            current = current->next;
            cleanupReviewHashNode(temp);
        }
    }
}


// Function to assign feedback based on total sentiment score
void assignFeedback(int sentiment) {
    // Functionality to provide feedback based on sentiment analysis
    // This function can be implemented based on specific requirements
    // For demonstration purposes, it could print feedback messages based on sentiment score.
    // Example:
    // Feedback assignment logic...
    // This function was not implemented in the provided code snippet.
    printf("Customer Research: Understand your customers' needs, preferences, and pain points through surveys, interviews, and feedback analysis.\n");
    printf("Competitive Analysis: Evaluate competitors' products to identify areas where your product can differentiate and excel.\n");
    printf("Set Clear Goals: Define specific, measurable objectives forproduct improvement, such as increased user engagement or higher customer satisfaction ratings.\n");
    printf("Cross-Functional Collaboration: Involve teams from various departments like product management, engineering, design, marketing, and customer support to gather diverse perspectives and expertise.\n");
    printf("Prioritize Features: Prioritize features or enhancements based on customer feedback, market trends, and business strategy.\n");
    printf("Iterative Development: Adopt an iterative approach to product development, releasing updates or new features incrementally based on user feedback.\n");
    printf("Quality Assurance: Implement rigorous testing processes to ensure the product is reliable, bug-free, and meets quality standards.\n");
    printf("Usability Testing: Conduct usability testing to identify any usability issues and make the product more intuitive and user-friendly.\n");
    printf("Performance Optimization: Optimize the product's performance to ensure fast loading times, responsiveness, and scalability.\n");
    printf("Accessibility: Ensure that the product is accessible to users with disabilities by following accessibility standards and guidelines.\n");
    printf("Security: Implement robust security measures to protect user data and prevent unauthorized access or breaches.\n");
    printf("Continuous Monitoring: Monitor key metrics and user feedback continuously to identify areas for improvement and address issues promptly.\n");
    printf("Feedback Mechanisms: Provide multiple channels for users to give feedback, such as in-app feedback forms, surveys, and customer support channels.\n");
    printf("Documentation and Support: Provide comprehensive documentation, tutorials, and customer support to help users make the most of the product and troubleshoot any issues they encounter.\n");
    printf("Regular Updates: Regularly release updates and enhancements to keep the product fresh, address user feedback, and stay ahead of competitors.\n");
    printf("Adaptability: Stay flexible and adaptable to changes in the market, technology, and user needs, and be willing to pivot or iterate based on new information.\n");
    printf("Transparency: Be transparent with customers about product updates, changes, and roadmaps to build trust and maintain customer satisfaction.\n");
    printf("Long-Term Vision: Have a clear long-term vision for the product and its evolution, aligning with the company's overall goals and strategy.\n");
}

// Function to Perform stemming or lemmatization on a word
void stemWord(char* word) {
    int len = strlen(word);
    if (len <= 3) {
        // Words with 3 characters or less are typically not stemmed
        return;
    }

    // Define common suffixes
    char* suffixes[] = { "es", "ed", "er", "ly", "ing" };
    int numSuffixes = sizeof(suffixes) / sizeof(suffixes[0]);

    for (int i = 0; i < numSuffixes; i++) {
        int suffixLen = strlen(suffixes[i]);
        if (len > suffixLen && strcmp(word + len - suffixLen, suffixes[i]) == 0) {
            // Remove the suffix from the word
            word[len - suffixLen] = '\0';
            return;
        }
    }
}

// Function to expand the sentiment lexicon by allowing users to add new keywords and sentiments
void expandLexicon(Node** root) {
    // Functionality to allow users to add new keywords and sentiments to the binary search tree
    char newKeyword[MAX_KEYWORD_LENGTH];
    int newSentiment;

    printf("Enter the new keyword: ");
    scanf("%s", newKeyword);
    printf("Enter the sentiment for the keyword (positive: 1, negative: -1, neutral: 0): ");
    scanf("%d", &newSentiment);

    *root = insert(*root, newKeyword, newSentiment);
    printf("New keyword added to the sentiment lexicon.\n");
}

// Function to add a review to the hash table
void addToReviewHashTable(char* productName, char* reviewText) {
    // Trim newline character from productName
    productName[strcspn(productName, "\n")] = '\0';

    // Calculate hash value
    unsigned long hash = 5381;
    int c;
    while ((c = *productName++) != '\0') {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    int index = hash % REVIEW_HASH_TABLE_SIZE;

    ReviewHashNode* current = reviewHashTable[index];
    ReviewHashNode* previous = NULL;

    while (current != NULL) {
        if (strcmp(current->productName, productName) == 0) {
            // Append reviewText to the existing reviews
            char* newReviewText = (char*)malloc(strlen(current->reviewText) + strlen(reviewText) + 3);
            sprintf(newReviewText, "%s\n%s", current->reviewText, reviewText);
            free(current->reviewText);
            current->reviewText = newReviewText;
            return;
        }
        previous = current;
        current = current->next;
    }

    // Create a new review node
    ReviewHashNode* newReview = (ReviewHashNode*)malloc(sizeof(ReviewHashNode));
    if (newReview == NULL) {
        printf("Memory allocation error while adding review to hash table.\n");
        return;
    }
    newReview->productName = strdup(productName); // Copy the product name
    
    newReview->reviewText = strdup(reviewText);
    newReview->next = NULL;

    if (previous == NULL) {
        // The new review is the first node in the linked list
        reviewHashTable[index] = newReview;
    } else {
        // Append the new review to the end of the linked list
        previous->next = newReview;
    }
}

// Function to search for reviews by product name in the hash table
ReviewHashNode* searchInReviewHashTable(char* productName) {
    char productNameCopy[MAX_KEYWORD_LENGTH];
    strcpy(productNameCopy, productName);
    removeNewline(productNameCopy);

    char* p = productNameCopy; // Pointer to iterate over productNameCopy

    unsigned long hash = 5381;
    int c;
    while ((c = *p++) != '\0') {  // Iterate using the pointer p
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    int index = hash % REVIEW_HASH_TABLE_SIZE;

    ReviewHashNode* current = reviewHashTable[index];
    while (current != NULL) {
        if (strcasecmp(current->productName, productName) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void removeNewline(char* str) {
    str[strcspn(str, "\n")] = '\0';
}

// Function to clean up memory allocated for the binary search tree
void cleanupTree(Node* root) {
    if (root != NULL) {
        cleanupTree(root->left);
        cleanupTree(root->right);
        free(root);
    }
}

// Function to clean up memory allocated for the linked list of reviews
void cleanupReviews(ReviewNode* head) {
    while (head != NULL) {
        ReviewNode* temp = head;
        head = head->next;
        free(temp->productName);
        free(temp->reviewText);
        free(temp);
    }
}


int main() {
    Node* keywordTree = NULL;
    ReviewNode* reviewList = NULL;

    char productName[MAX_KEYWORD_LENGTH];
    char input[MAX_REVIEW_LENGTH];

    for (int i = 0; i < REVIEW_HASH_TABLE_SIZE; i++) {
      reviewHashTable[i] = NULL;
    }

   // Load keywords and sentiments from external file
    FILE* keywordFile = fopen("key.txt", "r");
    if (keywordFile == NULL) {
        printf("Error opening keywords file.\n");
        return 1;
    }
    char keyword[MAX_KEYWORD_LENGTH];
    int sentiment;
    while (fscanf(keywordFile, "%s %d", keyword, &sentiment) == 2) {
        keywordTree = insert(keywordTree, keyword, sentiment);
    }
    fclose(keywordFile);

    int choice;
    int positiveCount = 0;
    int negativeCount = 0;
    int totalSentiment = 0;
    int count = 0;
    int totalInputs = 0;
    int exitFlag = 0;

    while (!exitFlag) {
        printf("\nMenu:\n");
        printf("1. Enter a review\n");
        printf("2. View reviews by product\n");
        printf("3. End review\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character left by scanf

        switch (choice) {
            case 1: {
                printf("Enter the product name: ");
                fgets(productName, sizeof(productName), stdin);
                removeNewline(productName);

                printf("Enter a review (or 'exit' to stop): ");
                fgets(input, sizeof(input), stdin);
                removeNewline(input);

                while (strcasecmp(input, "exit") != 0) {
                    toLowercase(input);
                    addReview(&reviewList, productName, input, keywordTree);
                    addToReviewHashTable(productName, input); // Add review to hash table

                    totalSentiment = 0;
                    count = 0;
                    tokenizeAndSearch(keywordTree, input, &totalSentiment, &count);

                    if (count > 0) {
                        printf("The sentiment of the review is: ");
                        if (totalSentiment > 0) {
                            printf("positive.\n");
                            positiveCount++;
                        } else if (totalSentiment < 0) {
                            printf("negative.\n");
                            negativeCount++;
                        } else {
                            printf("neutral.\n");
                        }
                    } else {
                        printf("No sentiment keywords found in the review.\n");
                    }

                    printf("Enter another review (or 'exit' to stop): ");
                    fgets(input, sizeof(input), stdin);
                    removeNewline(input);
                }
            }
            break;

            case 2: {
                char searchProductName[MAX_KEYWORD_LENGTH];
                printf("Enter the product name to view reviews: ");
                fgets(searchProductName, sizeof(searchProductName), stdin);
                removeNewline(searchProductName);
                displayReviewsByProduct(reviewList, searchProductName, keywordTree);
            }
            break;

            case 3: {
                printf("Exiting the program.\n");
                cleanupTree(keywordTree);
                cleanupReviews(reviewList);
                cleanupReviewHashTable();
                return 0;
            }
            break;

            default:
                printf("Invalid choice. Please enter a valid option.\n");
                break;
        }
    }


    cleanupTree(keywordTree);
    cleanupReviews(reviewList);
    cleanupReviewHashTable();

    return 0;
}