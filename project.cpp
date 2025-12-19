#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

// --- INITIALIZATION (Constants) ---
const int BLACKJACK = 21;
const int DEALER_MIN = 17;

//This card binds two pieces of data together to create a card which helps identify which face cards are which and there corresponding value
struct Card {
    string rank;
    int value;
};

// --- HELPER FUNCTIONS ---

// Discrete Structure: Calculates sum based on Set rules (Aces are dynamic, which means that they can either be a 1 or 11)
int calculateScore(const vector<Card>& hand) {
    int score = 0;
    int aces = 0;
    for (const auto& card : hand) {
        score += card.value;
        if (card.rank == "Ace") aces++;
    }
    while (score > BLACKJACK && aces > 0) {
        score -= 10;
        aces--;
    }
    return score;
}

// Probability Engine: Monte Carlo Simulation Function
double getWinPercentage(vector<Card> playerHand, Card dealerUpCard, vector<Card> remainingDeck) {
    int wins = 0;
    int simulations = 10000;
    auto rng = mt19937(time(0));

    for (int i = 0; i < simulations; ++i) {
        vector<Card> simDeck = remainingDeck;
        shuffle(simDeck.begin(), simDeck.end(), rng);

        vector<Card> simPlayer = playerHand;
        vector<Card> simDealer = {dealerUpCard, simDeck.back()};
        simDeck.pop_back();

        // Simple Simulation Strategy: Player hits until 17
        while (calculateScore(simPlayer) < 17) {
            simPlayer.push_back(simDeck.back());
            simDeck.pop_back();
        }

        int pScore = calculateScore(simPlayer);
        if (pScore > BLACKJACK) continue; // Loss

        while (calculateScore(simDealer) < DEALER_MIN) {
            simDealer.push_back(simDeck.back());
            simDeck.pop_back();
        }

        int dScore = calculateScore(simDealer);
        if (dScore > BLACKJACK || pScore > dScore) {
            wins++;
        } else if (pScore == dScore) {
            wins += 0.5; // Count push as half-win for % purposes
        }
    }
    return (double)wins / simulations * 100.0;
}

// --- MAIN GAME LOOP ---
int main() {
    // 1. Initialize Deck (Discrete Set)
    vector<Card> deck;
    string ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
    int values[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 10, 10, 11};

    for (int s = 0; s < 4; ++s) {
        for (int r = 0; r < 13; ++r) {
            deck.push_back({ranks[r], values[r]});
        }
    }

    auto rng = mt19937(time(0));
    shuffle(deck.begin(), deck.end(), rng);

    // 2. Deal Initial Cards
    vector<Card> playerHand, dealerHand;
    for (int i = 0; i < 2; ++i) {
        playerHand.push_back(deck.back()); deck.pop_back();
        dealerHand.push_back(deck.back()); deck.pop_back();
    }

    // 3. Game State & Probability Output
    cout << "Your score: " << calculateScore(playerHand) << endl;
    cout << "Dealer's up-card: " << dealerHand[0].rank << endl;
    
    double chance = getWinPercentage(playerHand, dealerHand[0], deck);
    cout << "--- Win Probability: " << chance << "% ---" << endl;

    // 4. Player Turn (Simplified)
    char choice;
    while (calculateScore(playerHand) < BLACKJACK) {
        cout << "(H)it or (S)tand? ";
        cin >> choice;
        if (tolower(choice) == 'h') {
            playerHand.push_back(deck.back());
            deck.pop_back();
            cout << "New score: " << calculateScore(playerHand) << endl;
            if (calculateScore(playerHand) > BLACKJACK) {
                cout << "Bust! Dealer wins." << endl;
                return 0;
            }
        } else break;
    }

    // 5. Dealer Turn & Resolution
    cout << "Dealer reveals: " << dealerHand[1].rank << endl;
    while (calculateScore(dealerHand) < DEALER_MIN) {
        dealerHand.push_back(deck.back());
        deck.pop_back();
    }

    int pFinal = calculateScore(playerHand);
    int dFinal = calculateScore(dealerHand);
    cout << "Final Scores - Player: " << pFinal << " Dealer: " << dFinal << endl;

    if (dFinal > 21 || pFinal > dFinal) cout << "You Win!" << endl;
    else if (pFinal < dFinal) cout << "Dealer Wins!" << endl;
    else cout << "It's a Push!" << endl;

    return 0;
}
