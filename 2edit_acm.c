#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// constant for Access Control Matrix text file
#define ACM_FILE "../ACM.txt"
#define NUM_USERS 5
#define NUM_FILES 6

// node struct for ACL linked list generation (for ACM)
//   - ACM represented using Access Control Lists, and ACL is by column
//	 - users is an array of 5 strings representing user perms (r, w, x, rx, rwx, etc.)
//	 - each sub array in users is of length 4 to handle max string (rwx) + '\0'
typedef struct ACLNode {
	char users[NUM_USERS][4];
    struct ACLNode *next;
} ACLNode;

// helper to insert linked list terms at the end (to create ACL)
void insert_node_end(ACLNode *node, char *acl[]) {
	// make an ACLNode pointer so value persists outside of function scope
	//   - use malloc to allocate memory for struct (so data persists)
	//   - must assign memory or else the variable just holds a random address
	ACLNode* newNode = (ACLNode*)malloc(sizeof(struct ACLNode));
	
	// update new node with ACL
	for (int i = 0; i < NUM_USERS; i++) {
		snprintf(newNode->users[i], 4, "%s", acl[i]);
	}
	// delete this: -------------------------- strcpy(newNode->users, acl, sizeof(newNode->users))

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
	char u1perms[4];
	char u2perms[4];
	char u3perms[4];
	char u4perms[4];
	char u5perms[4];	
	//char temp[NUM_USERS][4];	

	// discard first line with matrix headers
	fgets(line, sizeof(line), fp);

	// read first line of ACM (for file 1) to create head of linked list
	fgets(line, sizeof(line), fp);
	sscanf(line, "%*s %s %s %s %s %s", u1perms, u2perms, u3perms, u4perms, u5perms);  	
	
	char *temp[] = {u1perms, u2perms, u3perms, u4perms, u5perms};	
	for (int i = 0; i < NUM_USERS; i++) {
		snprintf(node->users[i], 4, "%s", temp[i]);
	}

	//node->users = temp; 	
	node->next = NULL;

	// read remaining lines of ACM (files 2-6) to create rest of linked list
	while (fgets(line, sizeof(line), fp) != NULL) {	
		
		// uses %*s to discard first string in each row (row label specifying file name)
		sscanf(line, "%*s %s %s %s %s %s", u1perms, u2perms, u3perms, u4perms, u5perms);
		printf("here\n");
		printf("%s %s %s %s %s %s\n", u1perms, u2perms, u3perms, u4perms, u5perms);	
		// workaround to modify strings within list of strings
		snprintf(temp[0], 4, "%s", u1perms);
		snprintf(temp[1], 4, "%s", u2perms);
		snprintf(temp[2], 4, "%s", u3perms);
		snprintf(temp[3], 4, "%s", u4perms);
		snprintf(temp[4], 4, "%s", u5perms);
		//temp = {u1perms, u2perms, u3perms, u4perms, u5perms};
		insert_node_end(node, temp);
	}
	fclose(fp);
}

// updates ACM by modifying permissions for 'user' regarding 'file' with 'perms'
void update_acm(ACLNode *node, int file, int u, char* perms) {
	ACLNode* temp = node;
	int term = 1;

	while (temp != NULL) {
		if(term == file) {
			// if matching file found, update corresponding user perms + add null char
			strncpy(temp->users[u-1], perms, sizeof(temp->users[u-1]) -1);
			temp->users[u-1][sizeof(temp->users[u-1])] = '\0';
			break;
		}
		temp = temp->next;
		term += 1;
	}
}

// updates text file ACM values from linked list of ACLs
//void update_txt(ACLNode *node) {
	//FILE *fp = fopen(ACM_FILE, "w");
	//if (fp == NULL) {
		//printf("file ACM.txt not found");
		//exit(EXIT_FAILURE);
	//}

	//char line[50];
	//char currentfile[7];
	//int count = 0;


	// discard first line with matrix headers
	//fgets(line, sizeof(line), fp);
	
	//while (fgets(line, sizeof(line), fp) != NULL) {
		//sscanf(line, "%6s", currentfile);
		//if (strcmp(currentfile, filename) == 0
	//}
	//fclose(fp);
//}

// helper function to print ACM with row/column labels
void print_acm(ACLNode *node) {
	ACLNode* temp = node;
	int filenum = 1;	

	printf("\tuser1\tuser2\tuser3\tuser4\tuser5\t\n");
	while (temp != NULL) {
		printf("file%d: \t%s\t%s\t%s\t%s\t%s\n", filenum, temp->users[0], temp->users[1],
			temp->users[2], temp->users[3], temp->users[4]);
		temp = temp->next;
		filenum++;
	}
}

int main(void) {
	int file;
	int user;
	char perms[4];

	while (1) {
		// initializes empty ACLNode and builds ACM (ACL linked list)
		//   - pass ACLNode n as a reference, as function takes pointer
		//   - this way, changes made to n in function are stored at address of n
		ACLNode n;
		load_acm(&n);

		printf("Loaded ACM from file '%s'. Current Matrix: \n", ACM_FILE);
		printf("------------------------------------------------\n");
		print_acm(&n);
		printf("------------------------------------------------\n\n");
	
		// if time permits, put in some validation for these inputs
		printf("Enter a file (1-%d): ", NUM_FILES);
		scanf("%d", &file);
	
		printf("Enter a user (1-%d): ", NUM_USERS);
		scanf("%d", &user);

		printf("\nPlease enter a new set of permissions: \n");
		printf("NOTE: Must be in order (r)ead, (w)rite, e(x)ecute\n");
		printf("\t- To add read and execute, enter 'rx'\n");
		printf("\t- To add only write, enter 'w'\n");
		printf("\t- (if no value is entered, default is assumed (x))\n");
		scanf("%3s", &perms);
		
		// clear input buffer
		while ((getchar()) != '\n');	
	
		printf("Updating permissions for user%d on file%d as '%s'.\n\n", user, file, perms);
		update_acm(&n, file, user, perms);
		
		// hacky way to pause loop and continue after key press
		printf("\nPermissions Updated! Press ENTER to continue.\n");
		getchar();
	}
	return 0;
}
