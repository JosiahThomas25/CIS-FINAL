Blackjack Probability Engine (C++)
A terminal-based Blackjack game implemented in C++ that features a Monte Carlo Simulation engine to provide real-time win probabilities for the player's hand.

🃏 Features
Dynamic Hand Scoring: Implements "Soft" vs "Hard" Ace logic (Aces count as 1 or 11).

Monte Carlo Engine: Simulates 10,000 "future" games every turn to calculate the mathematical win percentage.

Discrete Structures: Built using set theory principles for deck management and state machines for game flow.

🛠️ Tools & Attribution
Primary Language: C++

AI Assistance: This project was developed with the assistance of Google Gemini (Generative AI). I'm not sure if this is against the project guidelines but I wanted to attempt or at least submit something. I want to be transparent that I simply typed out the prompt and thought of the logic on how to create and that AI created all of the code. I only assisted in adding comments to help explain some parts. I also want to be fully transparent about this as well.

- Logic Design: Assisted in mapping the decision tree and dynamic Ace adjustment logic.

- Algorithm Optimization: Provided the framework for the Monte Carlo simulation to calculate win probabilities.

- Documentation: Assisted in explaining the intersection of Discrete Mathematics and the program's implementation.

🃏 Quick Start Guide
The Objective Beat the dealer by getting a score as close to 21 as possible without going over.

Card Values

2-10: Face value.

J, Q, K: 10.

Ace: 1 or 11 (Automatically adjusts to prevent you from busting).

How to Play

Check the Odds: Look at the Win Probability. If it's high (60%+), you're favored to win. If low (<40%), you may need to take a risk.

Make Your Move:

Hit (H): Take another card.

Stand (S): Keep your current total.

Dealer's Turn: The dealer reveals their card and must hit until they reach at least 17.

Win/Loss: Higher score wins. If you go over 21, you Bust and lose instantly.

Example Scenario

You: 16 | Dealer Up-card: 6

AI says: 62% Win Chance.

Strategy: Dealer is likely to bust. Stand and let the dealer take the risk.

🧠 Core Algorithm: Monte Carlo Simulation
The "Win Probability" displayed during gameplay is not a guess; it is calculated using the Law of Large Numbers.

Snapshot: The program takes the current state (your hand, the dealer's visible card, and the remaining cards in the deck).

Parallel Universes: It runs 10,000 simulations. In each simulation, it shuffles the remaining cards and plays out the hand following standard casino rules (Dealer hits until 17).

Result: The total number of wins is divided by the total simulations to provide a discrete probability.

🛠️ Code Structure
struct Card: Defines the properties of a single card.

calculateScore(): The logic engine for summing hand values and adjusting Aces.

getWinPercentage(): The probability engine that performs the Monte Carlo simulations.

main(): Handles the game loop, user input, and state transitions.

Future Improvements
Add a Graphical User Interface (GUI).
