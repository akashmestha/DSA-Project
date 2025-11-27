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
    struct ReviewNode* next;
} ReviewNode;

// Hash table node structure for storing reviews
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
void addReview(ReviewNode** head, char* productName, char* reviewText);
void displayReviewsByProduct(ReviewNode* head, char* productName);
void cleanupTree(Node* root);
void cleanupReviews(ReviewNode* head);
void assignFeedback(int sentiment);
void stemWord(char* word);
void expandLexicon(Node** root);
void generateBarChart(int positiveCount, int negativeCount, int neutralCount);
void addToReviewHashTable(char* productName, char* reviewText);
ReviewHashNode* searchInReviewHashTable(char* productName);
void removeNewline(char* str);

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
    char* token = strtok(input, " ,.!?");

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
        token = strtok(NULL, " ,.!?");
    }
}

// Function to add a review to the linked list of reviews
void addReview(ReviewNode** head, char* productName, char* reviewText) {
    ReviewNode* current = *head;
    while (current != NULL) {
        if (strcmp(current->productName, productName) == 0) {
            char* newReviewText = (char*)malloc(strlen(current->reviewText) + strlen(reviewText) + 3);
            sprintf(newReviewText, "%s\n%s", current->reviewText, reviewText);
            free(current->reviewText);
            current->reviewText = newReviewText;
            return;
        }
        current = current->next;
    }

    ReviewNode* newReview = (ReviewNode*)malloc(sizeof(ReviewNode));
    if (newReview != NULL) {
        newReview->productName = strdup(productName); // Copy the product name
        newReview->reviewText = strdup(reviewText);
        newReview->next = *head;
        *head = newReview;
    }
}

// Function to display reviews for a specific product
void displayReviewsByProduct(ReviewNode* head, char* productName) {
    printf("Searching for reviews of product: %s\n", productName);
    // Convert productName to lowercase

    char productNameLower[MAX_KEYWORD_LENGTH];
    strcpy(productNameLower, productName);
    toLowercase(productNameLower);
    
    while (head != NULL) {
        printf("Current product name: %s\n", head->productName);
        // Convert head->productName to lowercase for comparison
        char currentProductNameLower[MAX_KEYWORD_LENGTH];
        strcpy(currentProductNameLower, head->productName);
        toLowercase(currentProductNameLower);
        
        if (strcmp(currentProductNameLower, productNameLower) == 0) {
            printf("- Product: %s\n  Reviews:\n%s\n", head->productName, head->reviewText);
            return;
        }
        head = head->next;
    }
    printf("No reviews found for product '%s'.\n", productName);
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
    printf("Set Clear Goals: Define specific, measurable objectives for product improvement, such as increased user engagement or higher customer satisfaction ratings.\n");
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

// Function to perform stemming or lemmatization on a word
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

    // Create a new review node
    ReviewHashNode* newReview = (ReviewHashNode*)malloc(sizeof(ReviewHashNode));
    if (newReview == NULL) {
        printf("Memory allocation error while adding review to hash table.\n");
        return;
    }
    newReview->productName = strdup(productName); // Copy the product name
    newReview->reviewText = strdup(reviewText);
    newReview->next = NULL;

    // Insert the review into the hash table
    if (reviewHashTable[index] == NULL) {
        reviewHashTable[index] = newReview;
    } else {
        ReviewHashNode* current = reviewHashTable[index];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newReview;
    }
}



// Function to search for reviews by product name in the hash table
ReviewHashNode* searchInReviewHashTable(char* productName) {

    productName[strcspn(productName, "\n")] = '\0';

    // Calculate hash value
    unsigned long hash = 5381;
    int c;
    while ((c = *productName++) != '\0') {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }
    int index = hash % REVIEW_HASH_TABLE_SIZE;

    // Search for the product in the hash table
    ReviewHashNode* current = reviewHashTable[index];
    while (current != NULL) {
        if (strcmp(current->productName, productName) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void removeNewline(char* str) {
    str[strcspn(str, "\n")] = '\0';
}

int main() {
    Node* keywordTree = NULL;
    ReviewNode* reviewList = NULL;

    char productName[MAX_KEYWORD_LENGTH];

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
    int negativeCount = 0; // Counter for negative comments
    int totalSentiment = 0;
    int count = 0;
    int totalInputs = 0;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Enter a review\n");
        printf("2. View reviews by product\n");
        printf("3. End review\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character left by scanf

        switch (choice) {
            case 1:
            {
                printf("Enter the product name: ");
                fgets(productName, sizeof(productName), stdin);
                removeNewline(productName);

                char input[MAX_REVIEW_LENGTH];
                printf("Enter a review (or 'exit' to stop): ");
                fgets(input, sizeof(input), stdin);
                removeNewline(input);

                if (strcasecmp(input, "exit") == 0) {
                    break;
                }
                toLowercase(input);
                addReview(&reviewList, productName, input);
                addToReviewHashTable(productName, input);
                totalSentiment=0;
                count=0;
                tokenizeAndSearch(keywordTree, input, &totalSentiment, &count);

                if (count > 0) {
                    printf("The sentiment of the review is: ");

                    if (totalSentiment > 0) {
                        printf("positive.\n");
                        positiveCount++;
                    } else if (totalSentiment < 0) {
                        printf("negative.\n");
                        negativeCount++; // Increment negative comment count
                        if (negativeCount >= 5) {
                            printf("\nMaximum number of negative reviews entered. Terminating the program.\n");
                            assignFeedback(totalSentiment);
                            choice = 3;  // Exit the menu loop
                        }
                    } else {
                        printf("neutral.\n");
                    }
                    totalInputs++; // Increment totalInputs whenever a review is entered
                } else {
                    printf("No sentiment keywords found in the review.\n");
                }
            }
            break;

            case 2:
            {
                char searchProductName[MAX_KEYWORD_LENGTH];
                printf("Enter the product name to view reviews: ");
                fgets(searchProductName, sizeof(searchProductName), stdin);
                removeNewline(searchProductName);
                displayReviewsByProduct(reviewList, searchProductName);
            }
            break;

            case 3:
            {
                // Exit the program
                printf("Exiting the program.\n");
                cleanupTree(keywordTree);  // Cleanup for the binary search tree
                cleanupReviews(reviewList);  // Cleanup for the review list

                char productReport[MAX_KEYWORD_LENGTH];
                printf("Enter the product name for which you want to generate the report: ");
                fgets(productReport, sizeof(productReport), stdin);
                removeNewline(productReport);

                // Search for reviews of the specified product
                ReviewHashNode* productReviews = searchInReviewHashTable(productReport);
                if (productReviews != NULL) {
                printf("%d", productReport);
                    // Calculate sentiment for the specified product
                    int productTotalSentiment = 0;
                    int productCount = 0;
                    tokenizeAndSearch(keywordTree, productReviews->reviewText, &productTotalSentiment, &productCount);

                    printf("\n--- Report for Product: %s ---\n", productReport);
                    printf("Total Reviews: %d\n", productCount);
                    printf("Overall Sentiment: ");
                    if (productCount > 0) {
                        double productAverageSentiment = (double)productTotalSentiment / productCount;
                        if (productAverageSentiment > 0.5) {
                            printf("Positive\n");
                        } else if (productAverageSentiment < -0.5) {
                            printf("Negative\n");
                        } else {
                            printf("Neutral\n");
                        }
                        printf("Average Sentiment: %.2f\n", productAverageSentiment);

                        // Display bar chart for sentiment distribution
                        generateBarChart(positiveCount, negativeCount, productCount - abs(productTotalSentiment));

                        // Provide feedback based on sentiment
                        printf("Feedback based on sentiment analysis:\n");
                        if (productAverageSentiment > 0.5) {
                            printf("The overall sentiment of the reviews for this product is positive.\n");
                            // Provide specific recommendations for positive sentiment
                        } else if (productAverageSentiment < -0.5) {
                            printf("The overall sentiment of the reviews for this product is negative.\n");
                            // Provide specific recommendations for negative sentiment
                        } else {
                            printf("The overall sentiment of the reviews for this product is neutral.\n");
                            // Provide general recommendations for neutral sentiment
                        }
                    } else {
                        printf("No reviews found for product '%s'.\n", productReport);
                    }
                }
                break;
            }

            default:
                printf("Invalid choice. Please enter a valid option.\n");
                break;
        }
    }

    return 0;
}
