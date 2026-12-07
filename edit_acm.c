#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// constant for Access Control Matrix text file
#define ACM_FILE "../ACM.txt"
#define NUM_USERS 5
#define NUM_FILES 6

// struct to handle individual columns for Access Control Matrix
//   - (ACM is represented using Access Control Lists, ACL is by column)
//   - 5 Strings representing permissions for 5 users (r, w, x, rw, rwx, etc.)
//   - uses char[4] to handle largest possible permission string (rwx) + '\0'
typedef struct {
    char user1[4];
    char user2[4];
    char user3[4];
    char user4[4];
    char user5[4];
} ACL;

// node struct for ACL linked list generation (for ACM)
typedef struct ACLNode {
	ACL ACMFile;
    struct ACLNode *next;
} ACLNode;

// helper to insert linked list terms at the end (to create ACL)
void insert_node_end(ACLNode *node, ACL acl) {
	// make an ACLNode pointer so value persists outside of function scope
	//   - use malloc to allocate memory for struct (so data persists)
	//   - must assign memory or else the variable just holds a random address
	ACLNode* newNode = (ACLNode*)malloc(sizeof(struct ACLNode));
	
	// update new node with ACL
	newNode->ACMFile = acl;
	newNode->next = NULL;

	// use temp node to traverse through actual node (assign temp to pointer of node)
	ACLNode* temp = node;
	
	// traverse until last node, then set next pointer of last node to the new one
	//   - recall: a->b is a shorthand for (*a).b aka dereference then access
	while (temp->next != NULL) {
		temp = temp->next;
	}
	temp->next = newNode;
}

// retrieves ACM from file and builds linked list of ACLs
void load_acm(ACLNode *node) {
	FILE *fp = fopen(ACM_FILE, "r");
	if (fp == NULL) {
		printf("file ACM.txt not found");
		exit(EXIT_FAILURE);
	}

	char line[50];
	
	// discard first line with matrix headers
	fgets(line, sizeof(line), fp);

	ACL temp;

	// read first line of ACM (for file 1) to create head of linked list
	fgets(line, sizeof(line), fp);
	sscanf(line, "%*s %s %s %s %s %s", temp.user1, temp.user2, temp.user3, temp.user4, temp.user5);
	node->ACMFile = temp; 	
	node->next = NULL;

	// read remaining lines of ACM (files 2-6) to create rest of linked list
	while (fgets(line, sizeof(line), fp) != NULL) {	
		
		// uses %*s to discard first string in each row (row label specifying file name)
		sscanf(line, "%*s %s %s %s %s %s", temp.user1, temp.user2, temp.user3, temp.user4, temp.user5);
		
		insert_node_end(node, temp);
	}
	fclose(fp);
}

// updates ACM by modifying permissions for 'user' regarding 'file' with 'perms'
void update_acm(ACLNode *node, int file, char* user, char* perms) {
	ACLNode* temp = node;
	int term = 1;

	// can we just ignore how messy this was handled
	while (temp != NULL) {
		if(term == file) {
			// if matching file found, update corresponding user perms + add null char
			if (strcmp("user1", user) == 0) {
				strncpy(temp->ACMFile.user1, perms, sizeof(temp->ACMFile.user1) -1);
				temp->ACMFile.user1[sizeof(temp->ACMFile.user1)-1] = '\0';
			}
			if (strcmp("user2", user) == 0) {
				strncpy(temp->ACMFile.user2, perms, sizeof(temp->ACMFile.user2) -1);
				temp->ACMFile.user2[sizeof(temp->ACMFile.user2)-1] = '\0';
			}
			if (strcmp("user3", user) == 0) {
				strncpy(temp->ACMFile.user3, perms, sizeof(temp->ACMFile.user3) -1);
				temp->ACMFile.user3[sizeof(temp->ACMFile.user3)-1] = '\0';
			}	
			if (strcmp("user4", user) == 0) {
				strncpy(temp->ACMFile.user4, perms, sizeof(temp->ACMFile.user4) -1);
				temp->ACMFile.user4[sizeof(temp->ACMFile.user4)-1] = '\0';
			}
			if (strcmp("user5", user) == 0) {
				strncpy(temp->ACMFile.user5, perms, sizeof(temp->ACMFile.user5) -1);
				temp->ACMFile.user5[sizeof(temp->ACMFile.user5)-1] = '\0';
			}
		}
		temp = temp->next;
		term += 1;
	}	
}

// updates text file ACM values from linked list of ACLs
void update_txt(ACLNode *node) {
	FILE *tempf = fopen("temp.txt", "w");
	ACLNode* temp = node;
	int filenum = 1;

	fprintf(tempf, "\tuser1\tuser2\tuser3\tuser4\tuser5\t\n");
	while (temp != NULL) {
		fprintf(tempf, "file%d: \t%s\t%s\t%s\t%s\t%s\n", filenum, temp->ACMFile.user1,
			temp->ACMFile.user2, temp->ACMFile.user3, temp->ACMFile.user4, temp->ACMFile.user5);
		temp = temp->next;
		filenum++;
	}	
	fclose(tempf);

	// removes old file and replaces with new ACM file
	remove(ACM_FILE);
	rename("temp.txt", ACM_FILE);
}

// helper function to print ACM with row/column labels
void print_acm(ACLNode *node) {
	ACLNode* temp = node;
	int filenum = 1;	

	printf("\tuser1\tuser2\tuser3\tuser4\tuser5\t\n");
	while (temp != NULL) {
		printf("file%d: \t%s\t%s\t%s\t%s\t%s\n", filenum, temp->ACMFile.user1, temp->ACMFile.user2,
			temp->ACMFile.user3, temp->ACMFile.user4, temp->ACMFile.user5);
		temp = temp->next;
		filenum++;
	}
}

int main(void) {
	int file;
	char user[6];
	char perms[4];

	ACLNode n;
	load_acm(&n);

	while (1) {
		// initializes empty ACLNode and builds ACM (ACL linked list)
		//   - pass ACLNode n as a reference, as function takes pointer
		//   - this way, changes made to n in function are stored at address of n
		//ACLNode n;
		//load_acm(&n);

		printf("Loaded ACM from file '%s'. Current Matrix: \n", ACM_FILE);
		printf("------------------------------------------------\n");
		print_acm(&n);
		printf("------------------------------------------------\n\n");
	
		// if time permits, put in some validation for these inputs
		printf("Enter a file (1-6): ");
		scanf("%d", &file);
	
		printf("Enter a user (user1-user5): ");
		scanf("%5s", &user);

		printf("\nPlease enter a new set of permissions: \n");
		printf("NOTE: Must be in order (r)ead, (w)rite, e(x)ecute\n");
		printf("\t- To add read and execute, enter 'rx'\n");
		printf("\t- To add only write, enter 'w'\n");
		printf("\t- To set public default, enter 'd'\n");
		scanf("%3s", &perms);
		
		// clear input buffer
		while ((getchar()) != '\n');	
	
		printf("Updating permissions for %s on file%d as '%s'.\n\n", user, file, perms);
		update_acm(&n, file, user, perms);
		update_txt(&n);		

		// hacky way to pause loop and continue after key press
		printf("\nPermissions Updated! Press ENTER to continue.\n");
		getchar();
	}
	return 0;
}
