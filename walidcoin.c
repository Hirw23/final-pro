#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BLOCKS 100

typedef struct {
    int index;
    char sender[50];
    char receiver[50];
    int amount;
    char previousHash[64];
    char hash[64];
} Block;

Block blockchain[MAX_BLOCKS];
int blockCount = 0;

void calculateHash(Block *block) {
    sprintf(block->hash, "%d%s%s%d%s",
            block->index,
            block->sender,
            block->receiver,
            block->amount,
            block->previousHash);
}

void createGenesisBlock() {
    Block genesis;
    genesis.index = 0;
    strcpy(genesis.sender, "SYSTEM");
    strcpy(genesis.receiver, "GENESIS");
    genesis.amount = 0;
    strcpy(genesis.previousHash, "0");
    calculateHash(&genesis);

    blockchain[blockCount++] = genesis;
}

void mineBlock(char miner[]) {
    Block newBlock;
    newBlock.index = blockCount;
    strcpy(newBlock.sender, "SYSTEM");
    strcpy(newBlock.receiver, miner);
    newBlock.amount = 50;  // mining reward
    strcpy(newBlock.previousHash, blockchain[blockCount - 1].hash);

    calculateHash(&newBlock);

    blockchain[blockCount++] = newBlock;

    printf("Block mined! %s received 50 WLC\n", miner);
}

int getBalance(char name[]) {
    int balance = 0;

    for(int i = 0; i < blockCount; i++) {
        if(strcmp(blockchain[i].receiver, name) == 0)
            balance += blockchain[i].amount;

        if(strcmp(blockchain[i].sender, name) == 0)
            balance -= blockchain[i].amount;
    }

    return balance;
}

void sendCoin(char sender[], char receiver[], int amount) {
    if(getBalance(sender) < amount) {
        printf("Insufficient balance!\n");
        return;
    }

    Block newBlock;
    newBlock.index = blockCount;
    strcpy(newBlock.sender, sender);
    strcpy(newBlock.receiver, receiver);
    newBlock.amount = amount;
    strcpy(newBlock.previousHash, blockchain[blockCount - 1].hash);

    calculateHash(&newBlock);

    blockchain[blockCount++] = newBlock;

    printf("Transaction successful!\n");
}

void viewBlockchain() {
    for(int i = 0; i < blockCount; i++) {
        printf("\nBlock %d\n", blockchain[i].index);
        printf("Sender: %s\n", blockchain[i].sender);
        printf("Receiver: %s\n", blockchain[i].receiver);
        printf("Amount: %d\n", blockchain[i].amount);
        printf("Previous Hash: %s\n", blockchain[i].previousHash);
        printf("Hash: %s\n", blockchain[i].hash);
    }
}

int main() {
    createGenesisBlock();

    int choice;
    char name[50], receiver[50];
    int amount;

    while(1) {
        printf("\n==== WALIDCOIN BLOCKCHAIN ====\n");
        printf("1. Mine Block\n");
        printf("2. Send Coin\n");
        printf("3. Check Balance\n");
        printf("4. View Blockchain\n");
        printf("5. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter miner name: ");
                scanf("%s", name);
                mineBlock(name);
                break;

            case 2:
                printf("Sender: ");
                scanf("%s", name);
                printf("Receiver: ");
                scanf("%s", receiver);
                printf("Amount: ");
                scanf("%d", &amount);
                sendCoin(name, receiver, amount);
                break;

            case 3:
                printf("Enter wallet name: ");
                scanf("%s", name);
                printf("Balance of %s: %d WLC\n", name, getBalance(name));
                break;

            case 4:
                viewBlockchain();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid option\n");
        }
    }

    return 0;
}

