#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure definition for a node in the binary search tree
typedef struct Node {
    char* keyword;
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
        newNode->keyword = strdup(keyword);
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

// Function to add a new keyword and sentiment to the binary search tree
Node* addKeyword(Node* root, char* keyword, int sentiment) {
    if (root == NULL) {
        return createNode(keyword, sentiment);
    }

    int compare = strcasecmp(keyword, root->keyword);
    if (compare < 0) {
        root->left = addKeyword(root->left, keyword, sentiment);
    } else {
        root->right = addKeyword(root->right, keyword, sentiment);
    }
    return root;
}

// Function to tokenize a review, search for sentiment keywords, and calculate total sentiment
void tokenizeAndSearch(Node* root, char* input, int* totalSentiment, int* count) {
    char* token = strtok(input, " ,.!?");

    while (token != NULL) {
        char stemmedToken[100];
        strcpy(stemmedToken, token);
        stemWord(stemmedToken); // Stem the token
        toLowercase(stemmedToken);
        int sentiment = search(root, stemmedToken); // Search for stemmed token
        if (sentiment == 0) {
            printf("'%s' sentiment not found in the lexicon. Please define it as positive (1), negative (-1), or neutral (0): ", stemmedToken);
            int newSentiment;
            scanf("%d", &newSentiment);
            root = addKeyword(root, stemmedToken, newSentiment); // Add the new keyword and sentiment
            sentiment = newSentiment;
        }
        *totalSentiment += sentiment;
        (*count)++;
        token = strtok(NULL, " ,.!?");
    }
}

// Function to tokenize a review, search for sentiment keywords, and calculate total sentiment
void tokenizeAndSearch(Node* root, char* input, int* totalSentiment, int* count) {
    char* token = strtok(input, " ,.!?");

    while (token != NULL) {
        char stemmedToken[100];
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
        newReview->productName = strdup(productName);
        newReview->reviewText = strdup(reviewText);
        newReview->next = *head;
        *head = newReview;
    }
}

// Function to display reviews for a specific product
void displayReviewsByProduct(ReviewNode* head, char* productName) {
    while (head != NULL) {
        if (strcmp(head->productName, productName) == 0) {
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
        free(root->keyword);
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
    char newKeyword[100];
    int newSentiment;

    printf("Enter the new keyword: ");
    scanf("%s", newKeyword);
    printf("Enter the sentiment for the keyword (positive: 1, negative: -1, neutral: 0): ");
    scanf("%d", &newSentiment);

    *root = insert(*root, newKeyword, newSentiment);
    printf("New keyword added to the sentiment lexicon.\n");
}

// Function to compare sentiment between two products based on their keyword tree
int main() {
    Node* keywordTree = NULL;
    ReviewNode* reviewList = NULL;

    char productName[100];
    printf("Enter the product name: ");
    fgets(productName, sizeof(productName), stdin);
    productName[strcspn(productName, "\n")] = '\0';

    // Load keywords and sentiments from external file
    FILE* keywordFile = fopen("key.txt", "r");
    if (keywordFile == NULL) {
        printf("Error opening keywords file.\n");
        return 1;
    }
    char keyword[100];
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
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character left by scanf

        switch (choice) {
            case 1:
                {
                    char input[100];

                    while (1) { // Allow multiple reviews until "exit" is entered
                        printf("Enter a review (or 'exit' to stop): ");
                        fgets(input, sizeof(input), stdin);
                        input[strcspn(input, "\n")] = '\0';

                        if (strcasecmp(input, "exit") == 0) {
                            break;
                        }

                        toLowercase(input);
                        addReview(&reviewList, productName, input); // Add the review to the linked list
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
                                    break; // Exit the review loop
                                }
                            } else {
                                printf("neutral.\n");
                            }
                            totalInputs++; // Increment totalInputs whenever a review is entered
                        } else {
                            printf("No sentiment keywords found in the review.\n");
                        }
                    }
                }
                break;
            case 2:
                {
                    char searchProductName[100];
                    printf("Enter the product name to view reviews: ");
                    fgets(searchProductName, sizeof(searchProductName), stdin);
                    searchProductName[strcspn(searchProductName, "\n")] = '\0';
                    displayReviewsByProduct(reviewList, searchProductName);
                }
                break;
            case 3:
                // Exit the program
                printf("Exiting the program.\n");
                cleanupTree(keywordTree);  // Cleanup for the binary search tree
                cleanupReviews(reviewList);  // Cleanup for the review list
                
                if (totalInputs > 0) {
                    double averageSentiment = (double)totalSentiment / count;
                    if (averageSentiment > 0.5) {
                        printf("\nAverage sentiment across all reviews: %.2f\n", averageSentiment);
                        printf("Great job! Customers are generally satisfied with your product. Here are some ideas to keep them happy:\n");
                        printf("* Focus on maintaining a high level of customer satisfaction through excellent customer service and product quality.\n");
                        printf("* Gather regular customer feedback to identify areas for minor improvements and ensure the product remains aligned with their needs.\n");
                        printf("* Consider introducing new features or functionalities that would further enhance the customer experience.\n");
                    }
                    else if (averageSentiment < -0.5) {
                        printf("The overall sentiment of the reviews is negative.\n");
                        printf("Your product has received negative feedback. Here are some steps to take:\n");
                        printf("* Conduct thorough customer research to understand the root causes of dissatisfaction.\n");
                        printf("* Prioritize addressing critical issues identified in the feedback to improve the core functionalities of the product.\n");
                        printf("* Consider usability testing to identify areas where the product can be made more user-friendly and intuitive.\n");
                    }   
                    else {
                        printf("The overall sentiment of the reviews is neutral.\n");
                        printf("The overall sentiment of the reviews is neutral. Here are some recommendations:\n");
                        printf("* Gather more customer feedback to gain deeper insights into their perceptions and identify areas for improvement.\n");
                        printf("* A/B test different product features or functionalities to see what resonates best with your target audience.\n");
                        printf("* Conduct market research to stay updated on industry trends and competitor offerings.\n");
                    }

                    // Display simple bar charts based on sentiment scores
                    generateBarChart(positiveCount, negativeCount, count - abs(totalSentiment));
                }
                else {
                    printf("\nNo reviews analyzed.\n");
                }

                return 0;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
                break;
        }
    }

    return 0;
}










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
                                    break; // Exit the review loop
                                }
                            } else {
                                printf("neutral.\n");
                            }
                            totalInputs++; // Increment totalInputs whenever a review is entered
                        } else {
                            printf("No sentiment keywords found in the review.\n");
                        }
                    }
                }