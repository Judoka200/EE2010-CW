
#include "Player.h"

// constructor - sets player health and starting energy
Player::Player(int health) : info(health) {
    energy = 7;
    maxEnergy = 7;
}


// removes energy from the player
void Player::removEnergy(int amount) {
    energy -= amount;
    if (energy < 0) energy = 0;
}

// sets the player's energy
void Player::setEnergy(int amount) {
    energy = amount;
}

// returns current energy
int Player::getEnergy() {
    return energy;
}

int Player::getMaxEnergy(){
    return maxEnergy;
}

// runs at the start of each turn
void Player::activateTurnStart() {
    energy = maxEnergy;
    info::activateTurnStart();
    
    for (int i = 0; i < 3; i++) {
        // Doesn't draw if hand limit is reached.
        if (Pdeck.getHand().size() < 7) {

            Pdeck.drawCard();
        }
    }
}

 
 playerDeck& Player::deck(){
     return Pdeck;
 }