#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store user account information
struct Account {
    int accountNumber;
    char name[50];
    int pin;
    float balance;
    char transactionHistory[10][100];
    int transactionCount;
};

// Global variables
struct Account accounts[10]; // Array to store multiple accounts
int accountCount = 0;
int currentUserIndex = -1;

// Function prototypes - ADDED ALL MISSING PROTOTYPES
void displayMainMenu();
void createAccount();
int login();
void displayATMMenu();
void checkBalance();
void deposit();
void withdraw();
void changePIN();
void viewTransactionHistory();
void saveTransaction(char *transaction);
void printReceipt(char *transaction);
int isAccountNumberUnique(int accountNumber);
void manageAccount(); // ADDED THIS
void saveTransactionForAccount(int accountIndex, char *transaction); // ADDED THIS

int main() {
    int choice;
    
    printf("=========================================\n");
    printf("      WELCOME TO ATM SIMULATION\n");
    printf("=========================================\n");
    
    do {
        displayMainMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                createAccount();
                break;
            case 2:
                if (login()) {
                    printf("\nLogin successful! Welcome, %s!\n", accounts[currentUserIndex].name);
                    manageAccount();
                } else {
                    printf("Login failed! Too many incorrect attempts.\n");
                }
                break;
            case 3:
                printf("Thank you for using our ATM System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 3);
    
    return 0;
}

// Display main menu with account creation option
void displayMainMenu() {
    printf("\n=========================================\n");
    printf("           MAIN MENU\n");
    printf("=========================================\n");
    printf("1. Create New Account\n");
    printf("2. Login to Existing Account\n");
    printf("3. Exit\n");
    printf("=========================================\n");
}

// Create new account
void createAccount() {
    if(accountCount >= 10) {
        printf("Maximum account limit reached! Cannot create more accounts.\n");
        return;
    }
    
    printf("\n=========================================\n");
    printf("          CREATE NEW ACCOUNT\n");
    printf("=========================================\n");
    
    // Account Number
    int accNumber;
    printf("Enter Account Number: ");
    scanf("%d", &accNumber);
    
    if(!isAccountNumberUnique(accNumber)) {
        printf("Error: Account number already exists!\n");
        return;
    }
    
    accounts[accountCount].accountNumber = accNumber;
    
    // Name
    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", accounts[accountCount].name); // Read string with spaces
    
    // PIN
    int pin, confirmPin;
    do {
        printf("Set 4-digit PIN: ");
        scanf("%d", &pin);
        
        if(pin < 1000 || pin > 9999) {
            printf("PIN must be a 4-digit number! Please try again.\n");
            continue;
        }
        
        printf("Confirm 4-digit PIN: ");
        scanf("%d", &confirmPin);
        
        if(pin != confirmPin) {
            printf("PINs do not match! Please try again.\n");
        }
    } while(pin != confirmPin);
    
    accounts[accountCount].pin = pin;
    
    // Initial Deposit
    float initialDeposit;
    do {
        printf("Enter Initial Deposit: $");
        scanf("%f", &initialDeposit);
        
        if(initialDeposit < 0) {
            printf("Initial deposit cannot be negative! Please try again.\n");
        }
    } while(initialDeposit < 0);
    
    accounts[accountCount].balance = initialDeposit;
    accounts[accountCount].transactionCount = 0;
    
    // Save initial deposit transaction
    char transaction[100];
    sprintf(transaction, "Account Created | Initial Deposit: $%.2f", initialDeposit);
    saveTransactionForAccount(accountCount, transaction);
    
    accountCount++;
    
    printf("\n✅ Account created successfully!\n");
    printf("   Account Number: %d\n", accNumber);
    printf("   Account Holder: %s\n", accounts[accountCount-1].name);
    printf("   Initial Balance: $%.2f\n", initialDeposit);
}

// Check if account number is unique
int isAccountNumberUnique(int accountNumber) {
    for(int i = 0; i < accountCount; i++) {
        if(accounts[i].accountNumber == accountNumber) {
            return 0; // Not unique
        }
    }
    return 1; // Unique
}

// Login function
int login() {
    int accountNumber, pin, attempts = 0;
    
    if(accountCount == 0) {
        printf("No accounts exist! Please create an account first.\n");
        return 0;
    }
    
    while(attempts < 3) {
        printf("\nEnter your account number: ");
        scanf("%d", &accountNumber);
        printf("Enter your PIN: ");
        scanf("%d", &pin);
        
        // Check if account exists and PIN is correct
        for(int i = 0; i < accountCount; i++) {
            if(accounts[i].accountNumber == accountNumber && accounts[i].pin == pin) {
                currentUserIndex = i;
                return 1; // Login successful
            }
        }
        
        attempts++;
        printf("Invalid account number or PIN. %d attempt(s) remaining.\n", 3 - attempts);
    }
    
    return 0; // Login failed
}

// Manage account after login - MOVED THIS FUNCTION BEFORE ITS CALL
void manageAccount() {
    int choice;
    
    do {
        displayATMMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                checkBalance();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                changePIN();
                break;
            case 5:
                viewTransactionHistory();
                break;
            case 6:
                printf("Logged out successfully. Returning to main menu.\n");
                currentUserIndex = -1;
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 6);
}

// Display ATM menu after login
void displayATMMenu() {
    printf("\n=========================================\n");
    printf("          ACCOUNT MANAGEMENT\n");
    printf("=========================================\n");
    printf("Welcome, %s!\n", accounts[currentUserIndex].name);
    printf("Account: %d\n", accounts[currentUserIndex].accountNumber);
    printf("-----------------------------------------\n");
    printf("1. Check Balance\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Change PIN\n");
    printf("5. View Transaction History\n");
    printf("6. Logout\n");
    printf("=========================================\n");
}

// Check account balance
void checkBalance() {
    printf("\n=========================================\n");
    printf("           ACCOUNT BALANCE\n");
    printf("=========================================\n");
    printf("Account Holder: %s\n", accounts[currentUserIndex].name);
    printf("Account Number: %d\n", accounts[currentUserIndex].accountNumber);
    printf("Available Balance: $%.2f\n", accounts[currentUserIndex].balance);
    printf("=========================================\n");
    
    // Save this transaction
    char transaction[100];
    sprintf(transaction, "Balance Inquiry: $%.2f", accounts[currentUserIndex].balance);
    saveTransaction(transaction);
}

// Deposit money
void deposit() {
    float amount;
    printf("\nEnter amount to deposit: $");
    scanf("%f", &amount);
    
    if(amount > 0) {
        accounts[currentUserIndex].balance += amount;
        printf("Deposit successful! New balance: $%.2f\n", accounts[currentUserIndex].balance);
        
        // Save this transaction
        char transaction[100];
        sprintf(transaction, "Deposit: $%.2f | New Balance: $%.2f", amount, accounts[currentUserIndex].balance);
        saveTransaction(transaction);
        
        // Print receipt
        printReceipt(transaction);
    } else {
        printf("Invalid amount! Please enter a positive value.\n");
    }
}

// Withdraw money
void withdraw() {
    float amount;
    printf("\nEnter amount to withdraw: $");
    scanf("%f", &amount);
    
    if(amount <= 0) {
        printf("Invalid amount! Please enter a positive value.\n");
    } else if(amount > accounts[currentUserIndex].balance) {
        printf("Insufficient funds! Your balance is $%.2f\n", accounts[currentUserIndex].balance);
    } else {
        accounts[currentUserIndex].balance -= amount;
        printf("Withdrawal successful! New balance: $%.2f\n", accounts[currentUserIndex].balance);
        
        // Save this transaction
        char transaction[100];
        sprintf(transaction, "Withdrawal: $%.2f | New Balance: $%.2f", amount, accounts[currentUserIndex].balance);
        saveTransaction(transaction);
        
        // Print receipt
        printReceipt(transaction);
    }
}

// Change PIN
void changePIN() {
    int currentPIN, newPIN, confirmPIN;
    
    printf("\nEnter your current PIN: ");
    scanf("%d", &currentPIN);
    
    if(currentPIN != accounts[currentUserIndex].pin) {
        printf("Incorrect current PIN!\n");
        return;
    }
    
    do {
        printf("Enter new 4-digit PIN: ");
        scanf("%d", &newPIN);
        
        if(newPIN < 1000 || newPIN > 9999) {
            printf("PIN must be a 4-digit number! Please try again.\n");
            continue;
        }
        
        printf("Confirm new 4-digit PIN: ");
        scanf("%d", &confirmPIN);
        
        if(newPIN != confirmPIN) {
            printf("PINs do not match! Please try again.\n");
        }
    } while(newPIN != confirmPIN);
    
    accounts[currentUserIndex].pin = newPIN;
    printf("PIN changed successfully!\n");
    
    // Save this transaction
    char transaction[100] = "PIN Changed Successfully";
    saveTransaction(transaction);
}

// View transaction history
void viewTransactionHistory() {
    printf("\n=========================================\n");
    printf("        TRANSACTION HISTORY\n");
    printf("=========================================\n");
    printf("Account Holder: %s\n", accounts[currentUserIndex].name);
    printf("Account Number: %d\n", accounts[currentUserIndex].accountNumber);
    printf("Current Balance: $%.2f\n", accounts[currentUserIndex].balance);
    printf("-----------------------------------------\n");
    
    if(accounts[currentUserIndex].transactionCount == 0) {
        printf("No transactions found.\n");
    } else {
        for(int i = 0; i < accounts[currentUserIndex].transactionCount; i++) {
            printf("%d. %s\n", i+1, accounts[currentUserIndex].transactionHistory[i]);
        }
    }
    printf("=========================================\n");
}

// Save transaction to history for specific account
void saveTransactionForAccount(int accountIndex, char *transaction) {
    // Get current time
    time_t t;
    struct tm *tm_info;
    time(&t);
    tm_info = localtime(&t);
    
    char timeStr[20];
    strftime(timeStr, 20, "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Format the transaction with timestamp
    char formattedTransaction[100];
    sprintf(formattedTransaction, "[%s] %s", timeStr, transaction);
    
    // Add to transaction history (keeping only last 10 transactions)
    int index = accounts[accountIndex].transactionCount;
    if(index < 10) {
        strcpy(accounts[accountIndex].transactionHistory[index], formattedTransaction);
        accounts[accountIndex].transactionCount++;
    } else {
        // Shift transactions to make room for new one
        for(int i = 0; i < 9; i++) {
            strcpy(accounts[accountIndex].transactionHistory[i], 
                   accounts[accountIndex].transactionHistory[i+1]);
        }
        strcpy(accounts[accountIndex].transactionHistory[9], formattedTransaction);
    }
}

// Save transaction to history for current user
void saveTransaction(char *transaction) {
    saveTransactionForAccount(currentUserIndex, transaction);
}

// Print receipt
void printReceipt(char *transaction) {
    printf("\n=========================================\n");
    printf("               RECEIPT\n");
    printf("=========================================\n");
    printf("Account Holder: %s\n", accounts[currentUserIndex].name);
    printf("Account Number: %d\n", accounts[currentUserIndex].accountNumber);
    
    // Get current time
    time_t t;
    struct tm *tm_info;
    time(&t);
    tm_info = localtime(&t);
    
    char timeStr[20];
    strftime(timeStr, 20, "%Y-%m-%d %H:%M:%S", tm_info);
    
    printf("Date/Time: %s\n", timeStr);
    printf("Transaction: %s\n", transaction);
    printf("=========================================\n");
    printf("Thank you for banking with us!\n");
    printf("=========================================\n\n");
}