#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Node {
    char* keyword;
    int sentiment;
    struct ReviewNode* positiveReviews;
    struct ReviewNode* negativeReviews;
    struct ReviewNode* neutralReviews;
    struct Node* left;
    struct Node* right;
} Node;

typedef struct ReviewNode {
    char* productName;
    char* reviewText;
    struct ReviewNode* next;
} ReviewNode;

Node* createNode(char* keyword, int sentiment);
Node* insert(Node* root, char* keyword, int sentiment);
int search(Node* root, char* keyword);
void toLowercase(char* str);
void tokenizeAndSearch(Node* root, char* input, int* totalSentiment, int* count);
void addReview(ReviewNode** head, char* productName, char* reviewText);
void displayReviews(ReviewNode* head);
void cleanup(Node* root);
void assignFeedback(int sentiment);
void addReviewToSentimentList(Node* productNode, int sentiment, char* reviewText);
void addReviewToSentiment(ReviewNode** head, char* reviewText);

int main() {
    Node* keywordTree = NULL;
    ReviewNode* reviewList = NULL;

    char productName[100];
    printf("Enter the product name: ");
    fgets(productName, sizeof(productName), stdin);
    productName[strcspn(productName, "\n")] = '\0';

    // Inserting keywords
    keywordTree = insert(keywordTree, "happy", 2);
    keywordTree = insert(keywordTree, "good", 2);
    keywordTree = insert(keywordTree, "great", 3);
    keywordTree = insert(keywordTree, "love", 3);
    keywordTree = insert(keywordTree, "excellent", 3);
    keywordTree = insert(keywordTree, "wonderful", 3);
    keywordTree = insert(keywordTree, "amazing", 3);
    keywordTree = insert(keywordTree, "awesome", 3);
    keywordTree = insert(keywordTree, "fantastic", 3);
    keywordTree = insert(keywordTree, "brilliant", 3);
    keywordTree = insert(keywordTree, "pleased", 2);
    keywordTree = insert(keywordTree, "joyful", 2);
    keywordTree = insert(keywordTree, "success", 2);
    keywordTree = insert(keywordTree, "recommend", 2);
    keywordTree = insert(keywordTree, "satisfactory", 2);
    keywordTree = insert(keywordTree, "positive", 2);
    keywordTree = insert(keywordTree, "better", 2);
    keywordTree = insert(keywordTree, "best", 2);
    keywordTree = insert(keywordTree, "delightful", 2);
    keywordTree = insert(keywordTree, "exceptional", 3);
    keywordTree = insert(keywordTree, "terrific", 3);
    keywordTree = insert(keywordTree, "superb", 3);
    keywordTree = insert(keywordTree, "impressive", 3);
    keywordTree = insert(keywordTree, "outstanding", 3);
    keywordTree = insert(keywordTree, "thrilled", 3);
    keywordTree = insert(keywordTree, "grateful", 2);
    keywordTree = insert(keywordTree, "ecstatic", 3);
    keywordTree = insert(keywordTree, "perfect", 3);
    
    
    // Negative keywords
    keywordTree = insert(keywordTree, "sad", -2);
    keywordTree = insert(keywordTree, "not", -2);
    keywordTree = insert(keywordTree, "bad", -2);
    keywordTree = insert(keywordTree, "terrible", -3);
    keywordTree = insert(keywordTree, "hate", -3);
    keywordTree = insert(keywordTree, "awful", -3);
    keywordTree = insert(keywordTree, "dislike", -2);
    keywordTree = insert(keywordTree, "disappointed", -2);
    keywordTree = insert(keywordTree, "annoyed", -2);
    keywordTree = insert(keywordTree, "frustrated", -2);
    keywordTree = insert(keywordTree, "horrible", -3);
    keywordTree = insert(keywordTree, "unhappy", -2);
    keywordTree = insert(keywordTree, "miserable", -3);
    keywordTree = insert(keywordTree, "fail", -2);
    keywordTree = insert(keywordTree, "problem", -2);
    keywordTree = insert(keywordTree, "bug", -2);
    keywordTree = insert(keywordTree, "issue", -2);
    keywordTree = insert(keywordTree, "negative", -2);
    keywordTree = insert(keywordTree, "worse", -2);
    keywordTree = insert(keywordTree, "worst", -3);
    keywordTree = insert(keywordTree, "flawed", -2);
    keywordTree = insert(keywordTree, "mistake", -2);
    keywordTree = insert(keywordTree, "not good", -2);
    keywordTree = insert(keywordTree, "unkind", -2);
    keywordTree = insert(keywordTree, "unenjoyable", -2);


    // Neutral keywords
    keywordTree = insert(keywordTree, "ok", 0);
    keywordTree = insert(keywordTree, "fine", 0);
    keywordTree = insert(keywordTree, "neutral", 0);
    keywordTree = insert(keywordTree, "so-so", 0);
    keywordTree = insert(keywordTree, "average", 0);
    keywordTree = insert(keywordTree, "normal", 0);
    keywordTree = insert(keywordTree, "fair", 0);
    keywordTree = insert(keywordTree, "alright", 0);
    keywordTree = insert(keywordTree, "okay", 0);


    char input[100];
    int totalSentiment = 0;
    int count = 0;
    int totalInputs = 0;
    int negativeCount = 0;

    while (1) {
        printf("Enter a review (or 'exit' to stop): ");
        fgets(input, sizeof(input), stdin);

        // Remove the newline character from fgets
        input[strcspn(input, "\n")] = '\0';

        if (strcasecmp(input, "exit") == 0) {
            break;
        }

        toLowercase(input);
        addReview(&reviewList, productName, input); // Add the review to the linked list

        int localTotalSentiment = 0;
        int localCount = 0;

        tokenizeAndSearch(keywordTree, input, &localTotalSentiment, &localCount);

        if (localCount > 0) {
            totalSentiment += localTotalSentiment;
            count += localCount;
            totalInputs++;

            printf("The sentiment of the review is: ");

            if (localTotalSentiment > 0) {
                printf("positive.\n");
            } else if (localTotalSentiment < 0) {
                printf("negative.\n");
                negativeCount++;
            } else {
                printf("neutral.\n");
            }

            if (negativeCount >= 5) {
                printf("\nToo many negative reviews entered. Terminating the program.\n");
                assignFeedback(localTotalSentiment);
                break;
            }
        } else {
            printf("No sentiment keywords found in the review.\n");
        }
    }

    // Display the entered reviews
    printf("\nReviews for %s:\n", productName);
    displayReviews(reviewList);

    if (totalInputs > 0) {
        double averageSentiment = (double)totalSentiment / count;
        
        printf("\nAverage sentiment across all reviews: %.2f\n", averageSentiment);

        if (averageSentiment > 0.5) {
            printf("The overall sentiment of the reviews is positive.\n");
        } else if (averageSentiment < -0.5) {
            printf("The overall sentiment of the reviews is negative.\n");
        } else {
            printf("The overall sentiment of the reviews is neutral.\n");
        }
    } else {
        printf("\nNo reviews analyzed.\n");
    }

    // Clean up allocated memory
    while (reviewList != NULL) {
        ReviewNode* temp = reviewList;
        reviewList = reviewList->next;
        free(temp->reviewText);
        free(temp);
    }

    cleanup(keywordTree);
    return 0;
}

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

void toLowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void tokenizeAndSearch(Node* root, char* input, int* totalSentiment, int* count) {
    char* token = strtok(input, " ,.!?");

    while (token != NULL) {
        toLowercase(token);
        int sentiment = search(root, token);
        if (sentiment != 0) {
            *totalSentiment += sentiment;
        }
        (*count)++;
        token = strtok(NULL, " ,.!?");
    }
}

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

void displayReviews(ReviewNode* head) {
    while (head != NULL) {
        printf("- Product: %s\n  Reviews:\n%s\n", head->productName, head->reviewText);
        head = head->next;
    }
}

void cleanup(Node* root) {
    if (root != NULL) {
        cleanup(root->left);
        cleanup(root->right);
        free(root->keyword);
        free(root);
    }
}

// Function to assign feedback based on sentiment score
void assignFeedback(int sentiment) {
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
    printf("Long-Term Vision: Have a clear long-term vision for the product and its evolution, and align product improvements with this vision.\n");
    printf("Employee Training and Development: Invest in training and development for employees to ensure they have the skills and knowledge needed to contribute effectively to product improvement efforts.\n");
    printf("Celebrate Successes: Acknowledge and celebrate successes and milestones achieved through product improvement efforts to motivate teams and foster a culture of innovation.\n");
}


void addReviewToSentimentList(Node* productNode, int sentiment, char* reviewText) {
    switch (sentiment) {
        case 1:
            addReviewToSentiment(&(productNode->positiveReviews), reviewText);
            break;
        case -1:
            addReviewToSentiment(&(productNode->negativeReviews), reviewText);
            break;
        case 0:
            addReviewToSentiment(&(productNode->neutralReviews), reviewText);
            break;
        default:
            break;
    }
}

void addReviewToSentiment(ReviewNode** head, char* reviewText) {
    ReviewNode* newReview = (ReviewNode*)malloc(sizeof(ReviewNode));
    if (newReview != NULL) {
        newReview->reviewText = strdup(reviewText);
        newReview->next = *head;
        *head = newReview;
    }
}