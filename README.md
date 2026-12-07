# CPS633 Lab 7

This lab project was created for the Compuer Security course at TMU.

Authors (by last name):
- Shaheed Headley
- Alexandra Julian
- Alex Nielsen
- Daniel Trakas

# Lab Project Structure

This lab contains 2 parts, implemented together in `main.c`:
1. Authentication Module
2. Authorization Module

## Project Description
This project utilizes the concept of a biometric typing behavior pattern to authenticate a user. If a user logs in to a system a certain amount of times, you will notice that there are patterns that emerge when they type. Also, if another person begins to type, it will be much easier to detect if they are the same person because two typists will have varying typing patterns.

Allow us to describe a simple example:
1. Bob - large hands, takes a short amount of time to traverse from key 6 to key z on his left hand (along with other examples)
2. Alice - small hands, takes a longer amount of time to traverse the same-hand distances that Bob would 

If we have a list of example typing behaviors using two metrics:
1. Fly Time - measures how long it takes to "fly" from key 1 to key 2
2. Dwell Time (of both keys) - measures how long the user presses on key 1 and key 2 respectively

Bob and Alice will have very different Fly and Dwell times, making it easy to distinguish who is typing, even if both type the password. However, this relies on a standard error rate being considered, as no two typing attempts will be perfectly identical to the millisecond (even if it is the same person). Therefore, with an error rate conservative enough to prevent Bob from typing as Alice (and vice versa), this error should also be lenient enough to allow Bob or Alice to type slightly differently each time, and still prove their identity. 

This example is instead implemented across 5 anonymous users, using the given user_X.txt files (where X is the user id) located in `user_input_files`. 

After authenticating, we authorize them based on two systems:
1. Access Control Lists (ACLs)
2. Role-Based Access Control (RBAC)

Continue writing here...


### Build Instructions
1. Create and enter a build directory to keep source files clean:
    `mkdir build && cd build`
2. Configure the project and generate build files:
    `cmake ..`
3. Compile the code into an executable:
    `cmake --build .`
4. Run the executable:
    `./okam`
5. To run the ACM editor:
	`./edit`

### Results
Resulting output of program is located in `results.txt`.

### Findings & Observations
1. As described in the project description, we found that you cannot implement the same estimated error for every single pair of users since their individual deviations may differ differently.
2. Specifically with authorization, we found ACL implementation to be streamlined through the use of linked lists.
