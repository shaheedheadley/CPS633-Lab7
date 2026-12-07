// imports
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h> // for fabs(), as abs() is in stdlib.h but only is for ints

// defined constants
#define NUM_USERS 5
#define MAX_ROWS 3000
#define NUM_SETS 6 
#define VERIFY_SETS 5
#define ACM_FILE "../ACM.txt"

// made a struct to turn the contents of each line read from the txt files
// into an object (last lab we did a messier method)
typedef struct {
    int key1;
    int key2;
    double fly_time;
    double dwell1;
    double dwell2;
} KeystrokeRow;

// same reason as above but for user instaed, its just cleaner
typedef struct {
    int id;
    int total_rows;
    int set_size;
    KeystrokeRow rows[MAX_ROWS];
} User;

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

// load user data from tab-delimited .txt file 
// (skipping the 1st header line, since its column titles)
int load_user_data(User *user, const char *filename) {
    // file sanity check, similar to last lab except the file should alreayd exist (dont make a new one)
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror(filename);
        return 0;
    }

    char line[256];
    // skip header line for reasons listed previously
    if (!fgets(line, sizeof(line), fp)) {
        // empty file sanity check
        fprintf(stderr, "Empty file: %s\n", filename);
        fclose(fp);
        return 0;
    }

    // smarter way to use structs to store row data instead
    // takes pointer reference of the row and assigns each space-delimited value to the corresponding attribute
    int count = 0;
    while (count < MAX_ROWS && fgets(line, sizeof(line), fp)) {
        KeystrokeRow *r = &user->rows[count];
        if (sscanf(line, "%d %d %lf %lf %lf",
                   &r->key1, &r->key2, &r->fly_time, &r->dwell1, &r->dwell2) == 5) {
            count++;
        }
    }

    fclose(fp);

    // minimum amount of row sanity check
    if (count < NUM_SETS) {
        fprintf(stderr, "Not enough rows in %s.\n", filename);
        return 0; // 0 = false
    }

    // allocats count information to user after sanity check
    user->total_rows = count;
    user->set_size = count / NUM_SETS;
    return 1; // 1 = true
}

// deviation calculation from given algorithm
// NOTE: fabs = floating point absoute value (standard abs() ints would make the probabilities too innaccurate)
double calculate_deviation(const KeystrokeRow *ref, const KeystrokeRow *mon, int n) {
    double digraph_sum = 0.0;
    double monograph_sum = 0.0;

    // digraphs: n - 1 iterations using Fly Time 
    for (int i = 0; i < n - 1; i++) {
        if (mon[i].fly_time > 0.0) {
            // if two keys have a short fly time, then that means they are relatively consecutive and therefore beside each other
            digraph_sum += fabs(ref[i].fly_time - mon[i].fly_time) / mon[i].fly_time;
        }
    }

    // monographs: n iterations using First Key Dwell Time
    for (int i = 0; i < n; i++) {
        if (mon[i].dwell1 > 0.0) {
            // if a single key  
            monograph_sum += fabs(ref[i].dwell1 - mon[i].dwell1) / mon[i].dwell1;
        }
    }

    // outermost layer of algorithm definition:
    // 1st part is digraph sum (1 / n-1, so we can multiply 1 by the sum)
    // 2nd part is monograph sum (1 / n, so we can multiply 1 by the sum)
    // 3rd part is scalar of 50
    return ((digraph_sum / (n - 1)) + (monograph_sum / n)) * 50.0;
}

// compute FAR and FRR for a given user at threshold Thr 
void evaluate_user_rates(const User users[NUM_USERS], int target_uid, double thr, double *far, double *frr) {
    int n_ref = users[target_uid].set_size;
    const KeystrokeRow *enroll_set = &users[target_uid].rows[0];

    int fr_count = 0;
    int fr_trials = VERIFY_SETS; // 5 "fake live" verification sets

    // False Rejects: target user's 5 verification sets vs. their enrollment set
    // (for FRR = False Rejects Rate)
    for (int s = 1; s <= VERIFY_SETS; s++) {
        const KeystrokeRow *ver_set = &users[target_uid].rows[s * n_ref];
        double D = calculate_deviation(enroll_set, ver_set, n_ref);
        if (D >= thr) {
            fr_count++;
        }
    }

    int fa_count = 0;
    int fa_trials = (NUM_USERS - 1) * VERIFY_SETS; // 4 other users * 5 sets = 20 impostor trials

    // False Accepts: other 4 users' verification sets vs. target user's enrollment set
    // (for FAR = False Acceptance Rate)
    for (int u = 0; u < NUM_USERS; u++) {
        if (u == target_uid) continue;
        int n_imp = users[u].set_size;
        int n_cmp = (n_ref < n_imp) ? n_ref : n_imp; // Safe bound if file lengths differ

        for (int s = 1; s <= VERIFY_SETS; s++) {
            const KeystrokeRow *imp_set = &users[u].rows[s * n_imp];
            double D = calculate_deviation(enroll_set, imp_set, n_cmp);
            if (D <= thr) {
                fa_count++;
            }
        }
    }

    // frequency/rate calculations for both FAs and FRs
    *frr = (double)fr_count / fr_trials;
    *far = (double)fa_count / fa_trials;
}

// estimate equal error rate (where far is about the same as frr)
// find the two thresholds with the lowerst difference
void find_eer(const User users[NUM_USERS], int target_uid) {
    double best_thr = 0.0;
    double best_diff = 1e9; // start at 1 billion
    double best_eer = 0.0;

    // brute force loop to find best threshold
    // could have used search algorithm to speed up (didnt want to)
    for (double thr = 0.0; thr <= 200.0; thr += 0.25) {
        double far = 0.0, frr = 0.0;
        evaluate_user_rates(users, target_uid, thr, &far, &frr);
        double diff = fabs(far - frr);
        if (diff < best_diff) {
            best_diff = diff;
            best_thr = thr;
            best_eer = (far + frr) / 2.0;
        }
    }

    // output to terminal/console (sanity check)
    printf("[Estimated EER threshold] = %.2f%%, eer = %.4f\n", best_thr, best_eer);
}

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

// handoff info to authorization module (runs when the devation is satisfied)
//   - traverses linked list of ACLs to determine permissions for user on specified file
void acl_authorization(ACLNode *node, int user_id, int file, char access_type) {
    ACLNode* temp = node;
	char perms[4];
	int index = 1;
	
	// rudimentary way of checking for access right matches
	int hits = 0;
	
	// retrieve node with matching file number
	while (index < file && temp != NULL) { 	
		temp = temp->next;
		index++;
	}

	// utilize a switch statement to find corresponding user perms with passed user_id
	switch (user_id) {
		case 1:
			strcpy(perms, temp->ACMFile.user1);
			break;
		case 2:
			strcpy(perms, temp->ACMFile.user2);
			break;
		case 3:
			strcpy(perms, temp->ACMFile.user3);
			break;
		case 4:
			strcpy(perms, temp->ACMFile.user4);
			break;
		case 5:
			strcpy(perms, temp->ACMFile.user5);
			break;
		default:
			break;
	}

	// handle default: if 'd' found in ACM, perm is x	
	if (strcmp(perms, "d") == 0) {
		strcpy(perms, "x");
	}

	printf("\nRequest Information:\n\tUser ID: %d\n\tFile #:%d\n\tRequested Access:%cs\n\tActual Access:%s\n\n",
		user_id, file, access_type, perms);

	// checking if access is default or not and handling accordingly
	for (int i = 0; i < strlen(perms); i++) {
		if (access_type == perms[i]) {
			printf("Your %c access request to file %d is granted.\n", access_type, file);
			hits++;
			break;
		}	
	}

	if (hits == 0) {
		printf("You only have %s access rights to file %d.\n", perms, file);
	}
}

int main(void) {
    // list of user text files
    User users[NUM_USERS];
    const char *data_files[NUM_USERS] = {
        "user_input_files/user1.txt", 
        "user_input_files/user2.txt", 
        "user_input_files/user3.txt", 
        "user_input_files/user4.txt", 
        "user_input_files/user5.txt"
    };

    // for each user assign the rows
    for (int u = 0; u < NUM_USERS; u++) {
        users[u].id = u + 1;
        if (!load_user_data(&users[u], data_files[u])) {
            return 1;
        }
        printf("Loaded %s: %d rows (%d rows/set)\n",
               data_files[u], users[u].total_rows, users[u].set_size);
    }

    // creates an initial ACL node and loads it with the ACM in ACM.txt
	ACLNode acl;
	load_acm(&acl);

	// vars needed for input 
    int claimed_uid, session_idx, target_file;
    double threshold;
    char access_type;

    // take in the 5 inputs needed to pass to authorization 
    printf("\nEnter User ID (1-5): ");
    scanf("%d", &claimed_uid);
    printf("Enter Verification Set (1-5): ");
    scanf("%d", &session_idx);
    printf("Enter Threshold %% (Thr): ");
    scanf("%lf", &threshold);
    printf("Enter File # (1-6): ");
    scanf("%d", &target_file);
    printf("Enter Access Requested (r/w/x): ");
    scanf(" %c", &access_type);

    // make sure that the id exists in the list of user ids (not out of range or not existing)
    int uid = claimed_uid - 1;
    if (uid < 0 || uid >= NUM_USERS || session_idx < 1 || session_idx > VERIFY_SETS) {
        printf("Access Failed!\n");
        return 0;
    }

    // get EER
    double far = 0.0, frr = 0.0;
    evaluate_user_rates(users, uid, threshold, &far, &frr);
    printf("\n[Metrics at Thr = %.2f%%] FAR = %.4f, FRR = %.4f\n", threshold, far, frr);
    find_eer(users, uid);

    // get deviation (apply the algorithm on the document)
    int n = users[uid].set_size;
    double D = calculate_deviation(&users[uid].rows[0], &users[uid].rows[session_idx * n], n);
    printf("[Session Deviation] D = %.4f\n", D);

    // if the deviation is lower than the given threshold, then pass to authorization
    // if not, the set has more varied input patterns that cause the algorithm to detect
    // certain things like having a different keyboard or shorter hands that cause some keys
    // to be longer in dwell and fly time than others; typing speed is not the only metric
    // used as a comparison from the verification set being used as a live login comparison
    if (D < threshold) {
        acl_authorization(&acl, users[uid].id, target_file, access_type);
    } else {
        printf("Access Failed!\n"); // fail if there the specified similarity requirement is not satisfied
    }

    return 0; // program finished
}
