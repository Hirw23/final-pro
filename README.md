WalidCoin Blockchain README file
Project Overview
WalidCoin (WLC) is a simple blockchain simulation written in C.
 It demonstrates how a basic cryptocurrency system works using:
Blocks


Mining rewards


Wallet balances


Transactions


Hash linking between blocks


This project is designed for learning purposes and runs in the terminal using a CLI (Command Line Interface).
Features
Genesis block creation


Mining system (50 WLC reward per block)


Send coins between users


Wallet balance calculation


View full blockchain history


Simple hash linking between blocks


How It Works
1. Genesis Block
When the program starts, it creates the first block (Genesis Block).
 This block has:
Sender: SYSTEM


Receiver: GENESIS


Amount: 0


2. Mining
When a user selects Mine Block, the system:
Creates a new block


Gives 50 WLC to the miner


Links the new block to the previous block using a hash


This simulates mining rewards in real blockchains.
3. Transactions
When sending coins:
The system checks the sender’s balance


If the balance is sufficient, it creates a new block


The transaction is stored permanently in the blockchain


If balance is too low, the transaction is rejected.
4. Wallet Balance
Balance is calculated by scanning all blocks:
Add coins received


Subtract coins sent


This follows the account-balance model.
Blockchain Structure
Each block contains:
Index


Sender


Receiver


Amount


Previous Hash


Current Hash


Each block’s hash depends on:
Block data


Previous block hash


This creates a chain structure.
How to Compile
If your compiler supports C99:
gcc walidcoin.c -std=c99 -o walidcoin

Run the program:
./walidcoin

Example Menu
==== WALIDCOIN BLOCKCHAIN ====

1. Mine Block
2. Send Coin
3. Check Balance
4. View Blockchain
5. Exit

Learning Objectives Demonstrated
Understanding blockchain structure


Mining reward generation


Account-based transaction model


Hash linking between blocks


CLI program development in C


