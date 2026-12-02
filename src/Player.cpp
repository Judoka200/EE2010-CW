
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

//Remove this probably
[[depreaceated]]
bool Player::playCard(card* c, info& target){   
    //check if card is in hand first
    bool inHand = false;
    for (card* check : Pdeck.getHand()){
        if(check == c){inHand = true;
        break;}

    }
    if (!inHand){
        std::cout << "playCard: card not in hand\n";
        return false;
    }
    //check energy cost to see if playable 
    if (getEnergy() < c->getCost()){
        std::cout<< "Not enough energy\n";
    }
 
    // adds attk value as block instead of damage if defence card
    if (c->getAttackType() == ATKTYPE::def){
        addBlock(c->getAttack());
    }
    else{



    //quick debug stuffs    
    std::cout << "Target health: " << target.getHealth() << std::endl;
    std::cout << "Card pointer: " << c << std::endl;
    std::cout << "Card attack: " << c->getAttack() << std::endl;
    std::cout << "atk type: " << c->getAttackType() <<std::endl;
         target.damage(c->getAttack());     // damage targt based on card attk 
    std::cout << "Damage successful" << std::endl;
    }

 return true;

}
 
 playerDeck& Player::deck(){
     return Pdeck;
 }