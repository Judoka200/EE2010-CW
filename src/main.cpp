// import classes
#include "card.h"
#include "cardGeneration.h"
#include "enemy.h"
#include "Player.h"
#include "combat.h"
#include "enemyGeneration.h"

//hi welcome to my cooool ui
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <map>
#include <optional>
#include <random>
#include <sstream>
#include <string>
#include <vector>

//Boost Libraries
#define BOOST_TEST_MODULE MyTest
#include <boost/test/included/unit_test.hpp>

//Unit Tests:


//card.cpp tests
BOOST_AUTO_TEST_CASE( test_card_header ) 
{
    //Checking if object is created properly
    card testCard1(1, "TestCard1", 5, 4, 3 , strike, 0, 0, 0, 0, static_cast<CardProperty>(0), 0, 0);
    //Checking parameters and getter functions
    BOOST_CHECK( testCard1.iD() == 1 );
    BOOST_CHECK( testCard1.getName() == "TestCard1");
    BOOST_CHECK( testCard1.getCost() == 5);
    BOOST_CHECK( testCard1.getAttack() == 4);
    BOOST_CHECK( testCard1.getRange() == 3);
    BOOST_CHECK( testCard1.getAttackType() == ATKTYPE::strike);
    BOOST_CHECK( testCard1.getEff(1) == 0);
    BOOST_CHECK( testCard1.getEff(2) == 0);
    BOOST_CHECK( testCard1.getEff(3) == 0);
    BOOST_CHECK( testCard1.getEff(4) == 0);
    BOOST_CHECK( testCard1.getProperty() == CardProperty::none);
    BOOST_CHECK( testCard1.getPropertyVal() == 0);
    BOOST_CHECK( testCard1.getExclusive() == 0);
}



//Player.cpp tests. Also testing relevant inherited info.cpp functions/attributes

BOOST_AUTO_TEST_CASE( test_player_header) 
{
    //Creating object
    Player ptest(15);
    //info.cpp test functions:

    //Checking parameters are set properly
    BOOST_CHECK( ptest.getMaxHealth() == 15 );

    //Checking setter and getter functions
    BOOST_CHECK( ptest.getHealth() == 15 );
    ptest.setHealth(12);
    BOOST_CHECK( ptest.getHealth() == 12 );
    //Checking damage calculation functions
    ptest.damage(6);
    BOOST_CHECK( ptest.getHealth() == 6 );
    ptest.heal(5);
    BOOST_CHECK( ptest.getHealth() == 11 );
    ptest.damage(12);
    BOOST_CHECK( ptest.getHealth() == 0 );

    ptest.setHealth(11);
    
    //Checking functions related to block meter
    BOOST_CHECK( ptest.getBlock() == 0);
    ptest.addBlock(3);
    BOOST_CHECK( ptest.getBlock() == 3);
    ptest.damage(4);
    BOOST_CHECK( ptest.getBlock() == 0);
    BOOST_CHECK( ptest.getHealth() == 10);

    //Checking getter functions for status effects.
    BOOST_CHECK( ptest.getPoison() == 0);
    BOOST_CHECK( ptest.getMadness() == 0);
    BOOST_CHECK( ptest.getBurning() == 0);
    BOOST_CHECK( ptest.getBleed() == 0);
    //Testing setter functions for status effects.
    ptest.addPoison(1);
    ptest.addMadness(2);
    ptest.addBurning(3);
    ptest.addBleed(4);
    BOOST_CHECK( ptest.getPoison() == 1);
    BOOST_CHECK( ptest.getMadness() == 2);
    BOOST_CHECK( ptest.getBurning() == 3);
    BOOST_CHECK( ptest.getBleed() == 4);

    ptest.setHealth(40); //Can set above maximum and below 0 for testing purposes. Function not used in game.
    
    //Testing that status damage is applied correctly
    ptest.activateStatus(1);
    BOOST_CHECK( ptest.getHealth() == 39);
    BOOST_CHECK( ptest.getPoison() == 0);

    ptest.activateStatus(2);
    BOOST_CHECK( ptest.getHealth() == 35);
    BOOST_CHECK( ptest.getMadness() == 0);

    ptest.activateStatus(3);
    BOOST_CHECK( ptest.getHealth() == 31);
    BOOST_CHECK( ptest.getBleed() == 3);

    ptest.activateStatus(4);
    BOOST_CHECK( ptest.getHealth() == 28);
    BOOST_CHECK( ptest.getBurning() == 2);

    

    //Testing player.cpp non-inherited functions
    //Testing functions related to energy.
    BOOST_CHECK( ptest.getEnergy() == 7);
    ptest.removEnergy(3);
    BOOST_CHECK( ptest.getEnergy() == 4);
    BOOST_CHECK( ptest.getMaxEnergy() == 7);
    ptest.setEnergy(6);
    BOOST_CHECK( ptest.getEnergy() == 6);
    
    //Testing polymorphic function activateTurnStart().
    ptest.addPoison(2);
    ptest.activateTurnStart();
    BOOST_CHECK( ptest.getHealth() == 26);
    BOOST_CHECK( ptest.getPoison() == 1);
    BOOST_CHECK( ptest.getEnergy() == 7);
    
    
}


//enemy.cpp tests. Also testing inherited info.cpp function.

BOOST_AUTO_TEST_CASE( test_enemy_header) 
{
    //Creating enemy object.
    enemy etest("Etest", 20);
    //Checking that object was created properly.
    //Also checking getter functions.
    //From enemy.cpp
    BOOST_CHECK( etest.getname() == "Etest");

    //From info.cpp.
    //Retesting info setter and getter functions.
    //Same tests as with player object.
    BOOST_CHECK( etest.getMaxHealth() == 20 );
    BOOST_CHECK( etest.getHealth() == 20 );
    etest.setHealth(12);
    BOOST_CHECK( etest.getHealth() == 12 );
    etest.damage(6);
    BOOST_CHECK( etest.getHealth() == 6 );
    etest.heal(5);
    BOOST_CHECK( etest.getHealth() == 11 );
    etest.damage(12);
    BOOST_CHECK( etest.getHealth() == 0 );

    etest.setHealth(11);
    BOOST_CHECK( etest.getBlock() == 0);
    etest.addBlock(3);
    BOOST_CHECK( etest.getBlock() == 3);
    etest.damage(4);
    BOOST_CHECK( etest.getBlock() == 0);
    BOOST_CHECK( etest.getHealth() == 10);

    BOOST_CHECK( etest.getPoison() == 0);
    BOOST_CHECK( etest.getMadness() == 0);
    BOOST_CHECK( etest.getBurning() == 0);
    BOOST_CHECK( etest.getBleed() == 0);
    etest.addPoison(1);
    etest.addMadness(2);
    etest.addBurning(3);
    etest.addBleed(4);
    BOOST_CHECK( etest.getPoison() == 1);
    BOOST_CHECK( etest.getMadness() == 2);
    BOOST_CHECK( etest.getBurning() == 3);
    BOOST_CHECK( etest.getBleed() == 4);

    etest.setHealth(40); //Can set above maximum for testing purposes. Function not used in game.
    
    etest.activateStatus(1);
    BOOST_CHECK( etest.getHealth() == 39);
    BOOST_CHECK( etest.getPoison() == 0);

    etest.activateStatus(2);
    BOOST_CHECK( etest.getHealth() == 35);
    BOOST_CHECK( etest.getMadness() == 0);

    etest.activateStatus(3);
    BOOST_CHECK( etest.getHealth() == 31);
    BOOST_CHECK( etest.getBleed() == 3);

    etest.activateStatus(4);
    BOOST_CHECK( etest.getHealth() == 28);
    BOOST_CHECK( etest.getBurning() == 2);

    etest.addPoison(2);
    etest.activateTurnStart();
    BOOST_CHECK( etest.getHealth() == 26);
    BOOST_CHECK( etest.getPoison() == 1);

    //deck() function tested in later test case as enemy deck has not been created yet.
    //enemyact() also tested later for same reason.
}



//Testing combat.cpp
BOOST_AUTO_TEST_CASE( test_combat_header ) 
{
    //Creating 4 distinct card objects to test different interactions
    card testCard1(1, "TestCard1", 5, 4, 0 , strike, 0, 0, 0, 0, static_cast<CardProperty>(0), 0, 0);
    card testCard2(2, "TestCard2", 6, 5, 0 , strike, 0, 0, 0, 0, static_cast<CardProperty>(0), 0, 0);
    card testCard3(3, "TestCard3", 3, 5, 0 , def, 0, 0, 0, 0, static_cast<CardProperty>(0), 0, 0);
    card testCard4(4, "TestCard4", 4, 3, 0 , def, 0, 0, 0, 0, static_cast<CardProperty>(0), 0, 0);

    //Creating player and enemy object as they are needed to test this header properly.
    Player p1(20);
    enemy e1("e1", 20);
    const std::string pName = "Player";

    //Testing the 3 possible parseAttack() outcomes.
    BOOST_CHECK( parseAttack(&testCard1, &testCard2) == 1);
    BOOST_CHECK( parseAttack(&testCard3, &testCard4) == 2); 
    BOOST_CHECK( parseAttack(&testCard2, &testCard4) == 3);

    //Testing resolveUnopposed() for attack and defence cards
    BOOST_CHECK ( resolveUnopposed(&testCard1, p1, e1, pName, e1.getname()) == "Player (TestCard1) unopposed: e1 takes 4");
    BOOST_CHECK ( resolveUnopposed(&testCard3, p1, e1, pName, e1.getname()) == "Player (TestCard3): gains 5 block");
    //Testing resolveClash() gives correct output
    BOOST_CHECK ( resolveClash(&testCard1, &testCard2, p1, e1, pName, e1.getname()) == "Player (TestCard1 4) vs e1 (TestCard2 5): Player takes 1");
}


//Testing playerDeck.cpp. Also testing cardGeneration.cpp which is fully used by playerdeck.cpp. 

BOOST_AUTO_TEST_CASE( test_playerdeck_header )
{
    //Creating player object as it is needed to access playerDeck functions.
    Player p1(16);
    //Testing that the function reads the text file correctly and generates the premade card list
    p1.deck().load("assets/card_lists/cards.txt");

    //Very cumbersome to show this function off using boost so using cout instead. Uncomment to verify on terminal.
    //p1.deck().show(); //Shows all cards in deck and hand.

    //Showing off how cards can move from deck vector to hand vector.
    for (int i = 0; i < 5; ++i) p1.deck().drawCard();
    
    BOOST_CHECK (p1.deck().getHand().size() == 5);
    /*
    std::cout << "Hand:" << std::endl;
    for (card* i : p1.deck().getHand()) {
        std::cout << i->getName() << std::endl;
    }
    */
    //Creating card object to test adding and removing cards to the deck
    card testCard1(30, "TestCard1", 5, 4, 0 , strike, 0, 0, 0, 0, static_cast<CardProperty>(0), 0, 0);
    p1.deck().addCard(&testCard1);
    BOOST_CHECK (p1.deck().getDeck()[p1.deck().getDeck().size() - p1.deck().getHand().size() - 1]->getName() == "TestCard1");
    //std::cout << p1.deck().getDeck()[p1.deck().getDeck().size() - p1.deck().getHand().size() - 1]->getName() << std::endl;
    //p1.deck().show();

    p1.deck().addCardToHand(&testCard1);
    BOOST_CHECK (p1.deck().getHand().back()->getName() == "TestCard1");
    //p1.deck().show();

    p1.deck().returnCardToDeck(&testCard1);
    BOOST_CHECK (p1.deck().getHand().size() == 5);
    BOOST_CHECK (p1.deck().getDeck()[p1.deck().getDeck().size() - p1.deck().getHand().size() - 1]->getName() == "TestCard1");

    p1.deck().clearHand();
    BOOST_CHECK (p1.deck().getHand().size() == 0);
    //p1.deck().show();

    p1.deck().removeCard(&testCard1);
    bool check = false;
    //Checking through deck to make sure card is removed.
    for (card* k: p1.deck().getDeck()){
        if (k->getName() == "TestCard1") {
            check = true;
        }
    }
    BOOST_CHECK (check == false);
}

BOOST_AUTO_TEST_CASE( test_enemy_generation_header ) 
{
    //Testing Loading enemies from text file. Also Loads enemy cards.
    std::vector<enemy> e2 = loadEnemy("assets/card_lists/enemies.txt");

    //Testing that parameters of enemies grabbed from text file were set properly
    BOOST_CHECK (e2[0].getname() == "grunt");
    BOOST_CHECK (e2[0].getHealth() == 5);
    BOOST_CHECK (e2[1].getname() == "not a grunt");
    BOOST_CHECK (e2[1].getHealth() == 50);
    BOOST_CHECK (e2[2].getname() == "punchingBag");
    BOOST_CHECK (e2[2].getHealth() == 2000);
    
    /*
    e2[0].deck().show();
    e2[1].deck().show();
    e2[2].deck().show();
    */

    // Checking that enemy deck is made properly for each enemy
    for (int o = 0; o < 3; o++) {

            BOOST_CHECK (e2[o].deck().getDeck()[0]->getName() == "Weak Strike");
            BOOST_CHECK (e2[o].deck().getDeck()[1]->getName() == "Normal Strike");
            BOOST_CHECK (e2[o].deck().getDeck()[2]->getName() == "Strong Strike");
            BOOST_CHECK (e2[o].deck().getDeck()[3]->getName() == "Weak Defend");
            BOOST_CHECK (e2[o].deck().getDeck()[4]->getName() == "Normal Defend");
            BOOST_CHECK (e2[o].deck().getDeck()[5]->getName() == "Strong Defend");

    }

    //Testing enemyact().
    e2[0].enemyact();
    //e2[0].deck().show();

    BOOST_CHECK (e2[0].deck().getHand().size() == 1);

}

/*

// ----- UI DRAWING FUNCTIONS ----- 
 
//big ups https://gist.github.com/Wesxdz/e8667fb20ce5864f758d39685d6547ce

// class is defined locally so it can manage everything like a function of its own and be instanced (problems occur when trying to put it in seperate file).
class RoundedRectangle : public sf::Shape {
public:
    explicit RoundedRectangle(const sf::Vector2f& size = {0.0f, 0.0f}, float radius = 0.0f, unsigned int cornerPointCount = 2)
        : m_size(size), m_radius(radius), m_cornerPointCount(cornerPointCount) {
        m_anglePerPoint = 90.0f / static_cast<float>(cornerPointCount);
        update();
    }
 
    void setSize(const sf::Vector2f& size) {
        m_size = size;
        update();
    }
 
    sf::Vector2f getSize() const {
        return m_size;
    }
 
    void setRadius(float radius) {
        m_radius = radius;
        update();
    }
 
    float getRadius() const {
        return m_radius;
    }
 
    void setCornerPointCount(unsigned int points) {
        m_cornerPointCount = points;
        m_anglePerPoint = 90.0f / static_cast<float>(points);
        update();
    }
 
    virtual std::size_t getPointCount() const override {
        return m_cornerPointCount * 4;
    }
 
    virtual sf::Vector2f getPoint(std::size_t index) const override {
        if (m_cornerPointCount == 0 || m_radius == 0.0f) {
            sf::RectangleShape rect(m_size);
            return rect.getPoint(index % 4);
        }
 
        std::size_t corner = index / m_cornerPointCount;
        float angle = 0.0f;
        bool isLastPointOnCorner = (index % m_cornerPointCount == m_cornerPointCount - 1);
 
        if (isLastPointOnCorner) {
            angle = 90.0f;
        } else {
            angle = static_cast<float>(index % m_cornerPointCount) * m_anglePerPoint;
        }
 
        sf::Vector2f centerOffset;
        switch (corner) {
        case 0:
            centerOffset = {m_radius, m_radius};
            angle -= 180.0f;
            break;
        case 1:
            centerOffset = {m_size.x - m_radius, m_radius};
            angle -= 90.0f;
            break;
        case 2:
            centerOffset = {m_size.x - m_radius, m_size.y - m_radius};
            break;
        case 3:
        default:
            centerOffset = {m_radius, m_size.y - m_radius};
            angle += 90.0f;
            break;
        }
 
        float rad = angle * static_cast<float>(M_PI) / 180.0f;
        return centerOffset + sf::Vector2f(std::cos(rad) * m_radius, std::sin(rad) * m_radius);
    }
 
private:
    sf::Vector2f m_size;
    float m_radius;
    unsigned int m_cornerPointCount;
    float m_anglePerPoint;
};

// managing slots for played cards:
#pragma region SLOT 
//card slot for holding cards in action slots
//c == nullptr -> the slot is empty
//target == -1 -> no enemy slot targeted yet
struct Slot {
    sf::Vector2f pos;
    card* c = nullptr;  // card in slot 
    int target = -1;    // currentl selected target number
    bool arriving = false;  //true while a card is still flying in (slot draws as empty until it lands)
    float arrowT = 0.f;     //0 -> 1 as the target arrow draws itself out
};
 
//determining card slot size (80x80 square u can adapt it)
static const sf::Vector2f kSlotSize(80.f, 80.f); //every slot uses this : )
 #pragma endregion


//the window is split in 2: the game area on the left and the battle log on the right
static const float kWindowW = 1280.f;
static const float kWindowH = 720.f;
static const float kLogWidth = 280.f;
static const float kGameW = kWindowW - kLogWidth;

#pragma region text format
//centering the text onto a still point for cards
//so its in the middle of the card
static void centerText(sf::Text& t, sf::Vector2f center) {
    sf::FloatRect b = t.getLocalBounds();
    t.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    t.setPosition(center);
}
 
//shrinks text so it fits inside width specified (maxW) (call AFTER centerText so it stays centerd)
static void shrinkToFit(sf::Text& t, float maxW) {
    float w = t.getLocalBounds().size.x;
    if (w > maxW) t.setScale({maxW / w, maxW / w});
}
 
//splits a string into lines that fit inside maxWidth (word wrap)
//used by the battle log so long messages don't run off the side
static std::vector<std::string> wrapText(const sf::Font& font, const std::string& s,
                                         unsigned int size, float maxWidth) {
    std::vector<std::string> lines;
    std::istringstream words(s);
    std::string word, line;
    while (words >> word) {
        std::string test = line.empty() ? word : line + " " + word;
        sf::Text t(font, test, size);
        if (t.getLocalBounds().size.x > maxWidth && !line.empty()) {
            lines.push_back(line);
            line = word;
        } else {
            line = test;
        }
    }
    if (!line.empty()) lines.push_back(line);
    if (lines.empty()) lines.push_back("");  //keeps blank entries as a blank line
    return lines;
}
#pragma endregion

#pragma region Battlelog
//draws the battle log panel on the right
//black rectangle, "Battle Log" title at the top, then the log entries underneath
//newest entry is at the bottom, old ones scroll off the top when it fills up
static void drawBattleLog(sf::RenderWindow& window, const sf::Font& font,
                          const std::vector<std::string>& entries) {
    const float pad = 14.f;
    const unsigned int textSize = 16;
    const float lineHeight = 22.f;
 
    //long ugly black rectangle
    sf::RectangleShape panel({kLogWidth, kWindowH});
    panel.setPosition({kGameW, 0.f});
    panel.setFillColor(sf::Color::Black);
    window.draw(panel);
 
    //line on left edge
    sf::RectangleShape edge({3.f, kWindowH});
    edge.setPosition({kGameW, 0.f});
    edge.setFillColor(sf::Color(90, 90, 90));
    window.draw(edge);
 
    //title
    sf::Text title(font, "Battle Log", 26);
    title.setFillColor(sf::Color::White);
    centerText(title, {kGameW + kLogWidth / 2.f, 30.f});
    window.draw(title);
 
    //line under title
    sf::RectangleShape divider({kLogWidth - pad * 2.f, 2.f});
    divider.setPosition({kGameW + pad, 56.f});
    divider.setFillColor(sf::Color(90, 90, 90));
    window.draw(divider);
 
    //wraps every entry then only keeps the last lines that fit
    std::vector<std::string> lines;
    for (const std::string& e : entries) {
        std::vector<std::string> wrapped = wrapText(font, e, textSize, kLogWidth - pad * 2.f);
        lines.insert(lines.end(), wrapped.begin(), wrapped.end());
    }
    const float top = 68.f;
    const int maxLines = static_cast<int>((kWindowH - top - pad) / lineHeight);
    int first = std::max(0, static_cast<int>(lines.size()) - maxLines);
 
    for (int i = first; i < static_cast<int>(lines.size()); ++i) {
        sf::Text t(font, lines[i], textSize);
        t.setFillColor(sf::Color(220, 220, 220));  //CHANGE text colour here
        t.setPosition({kGameW + pad, top + static_cast<float>(i - first) * lineHeight});
        window.draw(t);
    }
}
#pragma endregion

#pragma region anims
//size of a card sitting in your hand @ bottom
//flying cards grow or shrink between this and the action slot size
static const sf::Vector2f kHandCardSize(130.f, 180.f);
static const float kPi = 3.14159265f;
 
//struct for use when there is a card that's currently animating between your hand and an action slot
//toSlot = true is card travelling to ur action slot from ur hand
//toSlot = false is card travelling back 2 ur hand
//fromPos/fromSize = where it started
//t goes 0 -> 1 over the animation
struct FlyingCard {
    card* c;
    bool toSlot;
    int slot;
    sf::Vector2f fromPos;
    sf::Vector2f fromSize;
    float t = 0.f;
};

struct ClashAnimation{
    card* playerCard = nullptr;
    card* enemyCard  = nullptr;
    sf::Vector2f playerStart;
    sf::Vector2f enemyStart;
    float t = 0.f;
};

static float easeOutCubic(float t) {
    float u = 1.f - t;
    return 1.f - u * u * u;
}
 
//draws a specific card at any size
//used only while a card is flying
static void drawFlyingCard(sf::RenderWindow& window, const sf::Font& font, const sf::Texture& tex,
                           const std::string& name, sf::Vector2f topLeft, sf::Vector2f size, sf::Color tint,
                           sf::Color outlineColor, float outlineThickness) {
    sf::Sprite art(tex);
    art.setPosition(topLeft);
    art.setScale({size.x / static_cast<float>(tex.getSize().x),
                  size.y / static_cast<float>(tex.getSize().y)});
    art.setColor(tint);
    window.draw(art);

    // draw card base
    RoundedRectangle shape(size, 5.f, 8);
    shape.setPosition(topLeft);
    shape.setFillColor(sf::Color::Transparent);
    shape.setOutlineThickness(outlineThickness);
    shape.setOutlineColor(outlineColor);
    window.draw(shape);

    //draw label on card base
    //label shrinks with the card (20 is the card in hand size)
    unsigned int fontSize = std::max(12u, static_cast<unsigned int>(20.f * size.x / kHandCardSize.x));
    // define label text
    sf::Text label(font, name, fontSize);
    label.setFillColor(sf::Color::Black);
    // center and resize then output
    centerText(label, {topLeft.x + size.x / 2.f, topLeft.y + 25.f * size.y / kHandCardSize.y});
    shrinkToFit(label, size.x - 16.f * size.x / kHandCardSize.x);
    window.draw(label);
}
#pragma endregion


//loops over the slots and builds a rectangle around each one
//basically this is how it chooses what slot ur hovering
static int slotAt(const std::vector<Slot>& slots, sf::Vector2f p) {
    for (int i = 0; i < static_cast<int>(slots.size()); ++i) {
        if (sf::FloatRect(slots[i].pos, kSlotSize).contains(p)) return i;
    }
    return -1;
}
 
#pragma region Draw info
//draws the health bar
static void drawHealthBar(sf::RenderWindow& window, const sf::Font& font,
                          sf::Vector2f topLeft, float width, int hp, float shownHp, int maxHp) {
    const float height = 22.f;
 
    //backing for the health bar
    sf::RectangleShape back({width, height});
    back.setPosition(topLeft);
    back.setFillColor(sf::Color(60, 60, 60));
    back.setOutlineThickness(2.f);
    back.setOutlineColor(sf::Color::Black);
    window.draw(back);
 
    //red ghost bar = the hp you just lost (gradual drain)
    //shownHp chases the real hp (see the animate section in the loop)
    sf::RectangleShape trail({width * (shownHp / static_cast<float>(maxHp)), height});
    trail.setPosition(topLeft);
    trail.setFillColor(sf::Color(230, 80, 80));
    window.draw(trail);
 
    //ratio = % of the bar i fill with color
    float ratio = static_cast<float>(hp) / static_cast<float>(maxHp);
    sf::RectangleShape fill({width * ratio, height});
    fill.setPosition(topLeft);
    fill.setFillColor(sf::Color(90, 200, 90));
    window.draw(fill);
 
    //label on the health bar showing health eg. '10/30hp'
    sf::Text label(font, std::to_string(hp) + "/" + std::to_string(maxHp) + "hp", 16);
    label.setFillColor(sf::Color::White);
    label.setOutlineColor(sf::Color::Black);
    label.setOutlineThickness(2.f);
    centerText(label, {topLeft.x + width / 2.f, topLeft.y + height / 2.f - 2.f});
    window.draw(label);
}
 
//small square status icons (poison, strength, slash etc.) shown in a row under the hp bar
//call it only by [name], not [name].png
static const float kIconSize = 28.f;  //icons are sqinched to this square size
static const float kIconGap = 4.f; // gap between icons
// function to draw icons
static void drawIcons(sf::RenderWindow& window, const std::map<std::string, sf::Texture>& textures,
                      const std::vector<std::string>& icons, float centerX, float top) {

    if (icons.empty()) return; // if no icons then skip this

    float n = static_cast<float>(icons.size());
    float totalWidth = n * kIconSize + (n - 1.f) * kIconGap; // finds the total width of the icon bar

    float x = centerX - totalWidth / 2.f;  //centers row under the hp bar
    for (const std::string& name : icons) {
        auto it = textures.find(name);
        if (it == textures.end()) continue;
 
        //draws a dark backing so light icons still read on the cave background
        sf::RectangleShape backing({kIconSize, kIconSize});
        backing.setPosition({x, top});
        backing.setFillColor(sf::Color(0, 0, 0, 140));
        backing.setOutlineThickness(2.f);
        backing.setOutlineColor(sf::Color::Black);
        window.draw(backing);

        //draws the icon over the backing
        sf::Sprite icon(it->second);
        icon.setPosition({x, top});
        icon.setScale({kIconSize / static_cast<float>(it->second.getSize().x),
                       kIconSize / static_cast<float>(it->second.getSize().y)});
        window.draw(icon);

        // shifts draw position to the side, ready to draw the next one
        x += kIconSize + kIconGap;
    }
}
 
//this draws the character rectangle
static void drawCharacter(sf::RenderWindow& window, const sf::Font& font,
                          sf::Vector2f topLeft, sf::Color colour,
                          const std::string& name, int hp, float shownHp, int maxHp,
                          int block,
                          const std::vector<std::string>& icons,
                          const std::map<std::string, sf::Texture>& iconTextures) {
    // draw rectangle for character
    const sf::Vector2f size(140.f, 220.f);
    sf::RectangleShape box(size);
    box.setPosition(topLeft);
    box.setFillColor(colour);
    box.setOutlineThickness(3.f);
    box.setOutlineColor(sf::Color::Black);
    window.draw(box);

    const float centerX = topLeft.x + size.x / 2.f;
    const float iconTop = topLeft.y - 8.f - kIconSize;  //icon row sits just above the character
    const float barTop = iconTop - 6.f - 22.f;          //22 = health bar height

    // draws the name of the character above the hp bar
    sf::Text nameText(font, name, 22);
    nameText.setFillColor(sf::Color::White);
    nameText.setOutlineColor(sf::Color::Black);
    nameText.setOutlineThickness(3.f);
    centerText(nameText, {centerX, barTop - 18.f});
    window.draw(nameText);

    //health bar a little wider than the character    
    drawHealthBar(window, font, {topLeft.x - 10.f, barTop},
                  size.x + 20.f, hp, shownHp, maxHp);

    //draw the current Block value
    sf::Text blockText(font, "Block: " + std::to_string(block), 18);
    blockText.setFillColor(sf::Color(100, 180, 255));
    blockText.setOutlineColor(sf::Color::Black);
    blockText.setOutlineThickness(2.f);

    // centers the text then draws it
    centerText(blockText, {centerX, barTop + 32.f});
    window.draw(blockText);

    //draw all of the Status icons
    drawIcons(window, iconTextures, icons, centerX, iconTop);
}

//draws an action slot (with the name of the card in it)
static void drawSlot(sf::RenderWindow& window, const sf::Font& font, const Slot& slot,
                     sf::Color base, bool selected, bool highlighted) {
    sf::RectangleShape box(kSlotSize);
    box.setPosition(slot.pos);
 
    //if the slot is filled, the color is solid and shows its full
    bool filled = slot.c != nullptr && !slot.arriving;  //arriving = card still flying in, so show it empty
    sf::Color fill = base;
    //if the slot is not filled, the color is transparent and shows its empty
    if (!filled) fill.a = 110;
    box.setFillColor(fill);
 
    //hilights the selected slot yellow if you click it otherwise black
    if (selected || highlighted) {
        box.setOutlineThickness(5.f);
        box.setOutlineColor(sf::Color(255, 200, 40));
    } else {
        box.setOutlineThickness(3.f);
        box.setOutlineColor(filled ? sf::Color::Black : base);
    }
    window.draw(box);
 
    //card title in the slot, shrunk so long names stay inside the box
    //CHANGE to a square card sprite when art is available
    if (filled) {
        sf::Text label(font, slot.c->getName(), 16);
        label.setFillColor(sf::Color::White);
        label.setOutlineColor(sf::Color::Black);
        label.setOutlineThickness(2.f);
        centerText(label, slot.pos + kSlotSize / 2.f);
        shrinkToFit(label, kSlotSize.x - 10.f);
        window.draw(label);

        //Split up name of card with attack value. Same process as above otherwise. Used \n to offset this down.
        sf::Text labelTwo(font, "\n\n\n\n" + std::to_string(slot.c->getAttack()), 14);
        labelTwo.setFillColor(sf::Color::White);
        labelTwo.setOutlineColor(sf::Color::Black);
        labelTwo.setOutlineThickness(2.f);
        centerText(labelTwo, slot.pos + kSlotSize / 2.f);
        shrinkToFit(labelTwo, kSlotSize.x - 10.f);
        window.draw(labelTwo);
    }
}
#pragma endregion

//draws an arced arrow above everything so u can see what each thing is connected to
//progress of the animation is how much of the arrow is drawn (0 = nothing, 1 = full arrow)
//the arrowhead remains on the leading edge of the drawn arrow while it grows
static void drawArcArrow(sf::RenderWindow& window, sf::Vector2f start, sf::Vector2f end, sf::Color color,
                         float progress = 1.f) {
    progress = std::min(1.f, progress);
    if (progress <= 0.f) return;
    const float headLen = 22.f;
    const float headHalfWidth = 12.f;
    const float thickness = 5.f;
    const float outline = 2.f;
    const int segments = 48;
 
    //making sure the midway point is above everything so it doesn't arc into it
    sf::Vector2f ctrl((start.x + end.x) / 2.f, std::min(start.y, end.y) - 160.f);
    sf::Vector2f d = end - ctrl;
    float len = std::sqrt(d.x * d.x + d.y * d.y);
    d /= len;

    //line ends at arrowhead
    sf::Vector2f lineEnd = end - d * headLen;
 
    //quadratic bezier curve for a smooth curve of the arrow over everything
    std::vector<sf::Vector2f> pts;
    for (int i = 0; i <= segments; ++i) {
        float t = progress * static_cast<float>(i) / segments;  //only samples the part drawn so far
        float u = 1.f - t;
        pts.push_back(start * (u * u) + ctrl * (2.f * u * t) + lineEnd * (t * t)); //curve formula
    }
 
    //lines are not allowed to be thick in sfml so u have to do this
    //uses strips to thicken it out like a ribbon
    auto drawStrip = [&](float width, sf::Color c) {
        sf::VertexArray strip(sf::PrimitiveType::TriangleStrip, pts.size() * 2);
        for (std::size_t i = 0; i < pts.size(); ++i) {
            sf::Vector2f a = pts[i == 0 ? 0 : i - 1];
            sf::Vector2f b = pts[std::min(i + 1, pts.size() - 1)];
            sf::Vector2f dir = b - a;
            float l = std::sqrt(dir.x * dir.x + dir.y * dir.y);
            if (l > 0.0001f) dir /= l; else dir = d;  //guards the first few frames when the arrow is tiny
            sf::Vector2f normal(-dir.y, dir.x);
 
            strip[2 * i].position = pts[i] + normal * (width / 2.f);
            strip[2 * i].color = c;
            strip[2 * i + 1].position = pts[i] - normal * (width / 2.f);
            strip[2 * i + 1].color = c;
        }
        window.draw(strip);
    };
    drawStrip(thickness + outline * 2.f, sf::Color(20, 20, 20));  // dark outline underneath
    drawStrip(thickness, color);
 
    //triangular arrowhead
    //while growing, the head sits on the end of the drawn line and points along the curve there
    //it also scales up over the first bit so it doesnt just pop in
    sf::Vector2f tip = end;
    sf::Vector2f base = lineEnd;
    sf::Vector2f headDir = d;
    float headScale = 1.f;
    if (progress < 1.f) {
        float t = progress;
        sf::Vector2f tangent = (ctrl - start) * (2.f * (1.f - t)) + (lineEnd - ctrl) * (2.f * t);
        float tl = std::sqrt(tangent.x * tangent.x + tangent.y * tangent.y);
        if (tl > 0.0001f) headDir = tangent / tl;
        headScale = std::min(1.f, progress / 0.15f);  //0.15 = how quickly the head grows to full size
        base = pts.back();
        tip = base + headDir * (headLen * headScale);
    }
    sf::Vector2f perp(-headDir.y, headDir.x);
    sf::ConvexShape head(3);
    head.setPoint(0, tip);
    head.setPoint(1, base + perp * (headHalfWidth * headScale));
    head.setPoint(2, base - perp * (headHalfWidth * headScale));
    head.setFillColor(color);
    head.setOutlineThickness(outline);
    head.setOutlineColor(sf::Color(20, 20, 20));
    window.draw(head);
}
 




//main where the actual code can be done
int main() {
 

    //seed rand() once here (drawCard() in playerDeck.cpp should NOT call srand itself)
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
 
    //initialise player, enemies and which enemy we are on
    Player p(16);
    int stage = 0; // used to show which enemy we are on.
    std::vector<enemy> e = loadEnemy("assets/card_lists/enemies.txt");  //vector of enemies to swap between
    p.deck().load("assets/card_lists/cards.txt");
    for (int i = 0; i < 5; ++i) p.deck().drawCard();
 
    p.deck().show();
 
    // create game window to draw and do everything on
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Card Game UI");
    window.setFramerateLimit(60);
    //load font from external file
    sf::Font font;
    if (!font.openFromFile("assets/Snowbell-Wp4g9.ttf")) {
        std::cerr << "Could not load font. Check the path in main.cpp\n";
        return 1;
    }
 
    //load background texture (cave bg scaled to the game area, not under the log)
    sf::Texture caveTexture;
    if (!caveTexture.loadFromFile("assets/cave.png")) {
        std::cerr << "Could not load assets/cave.png. Make sure it is copied next to the executable.\n";
        return 1;
    }
    caveTexture.setSmooth(true);
    sf::Sprite cave(caveTexture);
    cave.setScale({kGameW / static_cast<float>(caveTexture.getSize().x),
                   kWindowH / static_cast<float>(caveTexture.getSize().y)});

    //MEW2 game over screen background
    //stretched over whole window inc battle log
    sf::Texture gameOverTexture;
    if (!gameOverTexture.loadFromFile("assets/gameover.png")) {
        std::cerr << "Could not load assets/gameover.png. Make sure it is copied next to the executable.\n";
        return 1;
    }
    gameOverTexture.setSmooth(true);
    sf::Sprite gameOverScreen(gameOverTexture);
    gameOverScreen.setScale({kWindowW / static_cast<float>(gameOverTexture.getSize().x),
                             kWindowH / static_cast<float>(gameOverTexture.getSize().y)});

    //card backgrounds (card-bg1.png, card-bg2.png, card-bg3.png)
    //each card gets one of these picked at random
    //keep this vector alive for the whole program, don't resize it after loading
    std::vector<sf::Texture> cardTextures(3);
    for (int i = 0; i < 3; ++i) {
        std::string path = "assets/card-textures/card-bg" + std::to_string(i + 1) + ".png";
        if (!cardTextures[i].loadFromFile(path)) {
            std::cerr << "Could not load " << path << ". Make sure it is copied next to the executable.\n";
            return 1;
        }
        cardTextures[i].setSmooth(true);
    }

    //set up status icons
    //status icons: assets/effects/*.png and assets/attack-types/*.png
    //stored by file name (no .png) so u call them by name
    //missing files are skipped instead of stopping the game
    std::map<std::string, sf::Texture> iconTextures;
    const std::vector<std::pair<std::string, std::string>> iconFiles = {
        {"effects", "bleed"},   {"effects", "burn"},     {"effects", "madness"},
        {"effects", "minushp"}, {"effects", "plague"},   {"effects", "plushp"},
        {"effects", "poison"},  {"effects", "strength"}, {"effects", "vulnerable"},
        {"attack-types", "defend"}, {"attack-types", "slash"},
        {"attack-types", "stab"},   {"attack-types", "strike"},
    };
    for (const auto& f : iconFiles) {
        std::string path = "assets/" + f.first + "/" + f.second + ".png";
        if (iconTextures[f.second].loadFromFile(path)) {
            iconTextures[f.second].setSmooth(true);
        } else {
            std::cerr << "Could not load " << path << " (icon skipped)\n";
            iconTextures.erase(f.second);
        }
    }

    std::vector<std::string> iconNames;  //only used by the test keys for testing effect icons
    for (const auto& entry : iconTextures) iconNames.push_back(entry.first);
 
    // picks a random card background
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> pickBg(0, 2);
    std::map<int, int> cardBg;  //card id -> which background (0-2), picked once so it sticks

    // cycles through all player cards and assigns a background to all of them on a map with their id (cardBg)
    auto bgFor = [&](card* c) {
        int id = c->iD();
        if (!cardBg.count(id)) cardBg[id] = pickBg(rng);
        return cardBg[id];
    };
    #pragma region pos, slot, stat definitions

    // load player an enemy health values
    int maxEnergy = p.getEnergy();
    int turnNumber = 1;
    int playerMaxHp = p.getMaxHealth();
    float playerShownHp = static_cast<float>(p.getHealth());  //ghost bars start full
    float enemyShownHp = static_cast<float>(e[stage].getHealth());
 
    std::vector<std::string> playerIcons;
    std::vector<std::string> enemyIcons;
    std::size_t nextTestIcon = 0;

    //BATTLE LOG TEXT
    //each string is one entry in the log, newest at the bottom
    //eg. battleLog.push_back("Player used Card 3 on Enemy for 10 damage");
    std::vector<std::string> battleLog;
 
    //character positions (squeezed in so everything fits left of the log)
    const sf::Vector2f playerPos(130.f, 280.f);
    const sf::Vector2f enemyPos(730.f, 280.f);
    const sf::Color blue(70, 120, 220);
    const sf::Color red(220, 70, 70);
 
    //calls 3 action slots above each char
    const float slotY = 100.f;
    const float slotGap = 20.f;
    auto makeSlots = [&](float centerX) {
        std::vector<Slot> slots(3);
        float totalWidth = 3.f * kSlotSize.x + 2.f * slotGap;
        for (int i = 0; i < 3; ++i) {
            slots[i].pos = {centerX - totalWidth / 2.f + i * (kSlotSize.x + slotGap), slotY};
        }
        return slots;
    };
 
    //generate player and enemy slots
    std::vector<Slot> playerSlots = makeSlots(playerPos.x + 70.f); //70.f is horizontal offset
    std::vector<Slot> enemySlots = makeSlots(enemyPos.x + 70.f);
    int selectedCard = -1;  //card thats selected (-1=none)
    int selectedSlot = -1;  //slot thats selected (-1=none)
    
    bool showTargetWarning = false;

    //Arrays for holding info for making sure enemy slots can't be targeted multiple times at once.
    bool enemySlotSelected[3] = {false, false, false}; //Records whether an enemy slot is currently targeted.
    int playerSlotTarget[3] = {-1, -1, -1}; //Records which enemy slot a player slot was targeting. Needed for when right clicking player slots.

    //determines the color of the arrows drawn from your action slot to theirs
    //1st arrow = yellow, 2nd = red, 3rd = orange
    std::vector<int> arrowOrder;
    const sf::Color arrowColors[3] = {
        sf::Color(255, 230, 120),  // yellow
        sf::Color(235, 50, 50),    // red
        sf::Color(255, 150, 30),   // orange
    };
    #pragma endregion

    // cycles through enemy cards and assigns them
    #pragma region  En turn
    auto enemyTurn = [&](enemy& en) {
        for (int i = 0; i < 3; i++) {
            if (enemySlots[i].c != nullptr) { // checks for empty 
                continue;
            }
 
            card* enemyCard = en.enemyact();    // random card from enemy hand
 
            if (enemyCard == nullptr) { // checks for empty 
                break;
            }
            enemySlots[i].c = enemyCard;
            en.deck().returnCardToDeck(enemyCard);
            
        }
    };
    #pragma endregion

        enemyTurn(e[stage]);
 
    std::vector<card*> hand;    //shortcut variale  
    // refresh the hand vector based on player's hand
    auto syncHand = [&]() {
        hand = p.deck().getHand();
    };
    syncHand();

    // turn logic section
    auto resolveTurn = [&](){   
        bool enemyUsed[3] = {false, false, false}; //enemies three action slots
        const std::string pName = "Player";
        const std::string eName = e[stage].getname();
        battleLog.push_back("Turn " + std::to_string(turnNumber) + ":"); //Separates battle log by turn.

    // trigger player slots form left to right 
    for (int i = 0; i < 3; ++i) {
        card* playerCard = playerSlots[i].c;
        if (!playerCard) continue; // stops if no card in slot

        // gets targeted card
        int target = playerSlots[i].target;
        card* enemyCard = (target >= 0 && target < 3) ? enemySlots[target].c : nullptr;

        // battle log stuffs 
        // damage calc etc is done in resolveClash() and resolveUnopposed
        if (enemyCard) { // for clashes
            battleLog.push_back(resolveClash(playerCard, enemyCard, p, e[stage], pName, eName));
            enemyUsed[target] = true;
            p.activateStatus(3); // enemy and player take bleeding damage for doing something
            e[stage].activateStatus(3);
        } else { // for unopposed interaction
            battleLog.push_back(resolveUnopposed(playerCard, p, e[stage], pName, eName));
            e[stage].activateStatus(4); // enemy takes burning damage from unopposed interaction
        }

        // process player card statuses and extra effects
        // properties as listed in cardTemplate.txt
        if (playerCard->getProperty() == CardProperty::heal) {// heal X value

            p.heal(playerCard->getPropertyVal());

        } else if (playerCard->getProperty() == CardProperty::draw) { // draw X cards

            for (int j = 0; j < playerCard->getPropertyVal(); ++j) { //do x times
                
                // Doesn't draw if hand limit is reached.
                if (p.deck().getHand().size() < 7) {

                    p.deck().drawCard();
                }
            }

        } else if (playerCard->getProperty() == CardProperty::doMadness) { // deal madness + X damage

            e[stage].activateStatus(2);
            e[stage].damage(playerCard->getPropertyVal());

        } else if (playerCard->getProperty() == CardProperty::doStatus) { // deal damage equal the current build up of x status
            switch (playerCard->getPropertyVal()) {
                case 1:
                    e[stage].damage(e[stage].getPoison());
                    break;
                case 2:
                    e[stage].damage(e[stage].getMadness());
                    break;
                case 3:
                    e[stage].damage(e[stage].getBleed());
                    break;
                case 4:
                    e[stage].damage(e[stage].getBurning());
                    break;
                default: // do nothing if out of bounds
                    break;
            }
        }

        // add status effects to enemy
        e[stage].addPoison(playerCard->getEff(1));
        e[stage].addMadness(playerCard->getEff(2));
        e[stage].addBurning(playerCard->getEff(3));
        e[stage].addBleed(playerCard->getEff(4));

    }

    // cycle through enemy actions to resolve untargeted cards and enemy effects
    for (int i = 0; i < 3; ++i) {

        // untargeted cards
        if (enemySlots[i].c && !enemyUsed[i]) {
            battleLog.push_back(resolveUnopposed(enemySlots[i].c, e[stage], p, eName, pName));
            e[stage].activateStatus(3);
            p.activateStatus(4); // trigger burning for letting enemy get free hit
        }

        //enemy effects to player excluding draw cards as they would break things

        if (enemySlots[i].c->getProperty() == CardProperty::heal) {// heal X value to player

            e[stage].heal(enemySlots[i].c->getPropertyVal());

        } else if (enemySlots[i].c->getProperty() == CardProperty::doMadness) { // deal madness + X damage

            p.activateStatus(2);
            p.damage(enemySlots[i].c->getPropertyVal());

        } else if (enemySlots[i].c->getProperty() == CardProperty::doStatus) { // deal damage equal the current build up of x status
            switch (enemySlots[i].c->getPropertyVal()) {
                case 1:
                    p.damage(p.getPoison());
                    break;
                case 2:
                    p.damage(p.getMadness());
                    break;
                case 3:
                    p.damage(p.getBleed());
                    break;
                case 4:
                    p.damage(p.getBurning());
                    break;
                default: // do nothing if out of bounds
                    break;
            }
        }

        // add status effects to player based on card
        p.addPoison(enemySlots[i].c->getEff(1));
        p.addMadness(enemySlots[i].c->getEff(2));
        p.addBurning(enemySlots[i].c->getEff(3));
        p.addBleed(enemySlots[i].c->getEff(4));

    }


    // 3. clean up: played cards go back to the deck, slots empty
    // send used cards back to deck 
    for (Slot& slot : playerSlots) {
        if (slot.c) {
            p.deck().returnCardToDeck(slot.c);
        }
        slot.c = nullptr; slot.target = -1; slot.arrowT = 0.f; slot.arriving = false;
    }
    for (Slot& slot : enemySlots){
        slot.c = nullptr; slot.target = -1; 
    }
    arrowOrder.clear();
    selectedCard = -1;  //reset to unselected 
    selectedSlot = -1;

    //start of next turn prep
    e[stage].activateTurnStart();   // poison etc. + resets enemy block
    p.activateTurnStart();   // energy back to 3, status effects, draws a card

    
    //Resetting arrays that hold info for preventing enemy slot from being targeted multiple times at once.
    for (int i = 0; i < 3; i++) {
        enemySlotSelected[i] = false;
        playerSlotTarget[i] = -1;
    }
    // check if killed enemy 
        if  (e[stage].getHealth() == 0 && !(stage == e.size())) {
            stage++;// shift new enemy in
        }
    enemyTurn(e[stage]);         // refill enemy slots
    syncHand();
    };


    auto playClashes = [&]() {

        //make one ClashAnimation per player card, then one per untargeted enemy card
        std::vector<ClashAnimation> list;
        bool targeted[3] = {false, false, false}; //enemy slots to check against 

        // go through playerSlots cards:
        // - create new clash animation 
        for (int i = 0; i < 3; ++i) {
            if (!playerSlots[i].c) continue;

            ClashAnimation anim; //create clash animation for this slot 

            // add cards 
            anim.playerCard = playerSlots[i].c;
            anim.playerStart = playerSlots[i].pos;
            
            int tg = playerSlots[i].target;
            if (tg >= 0 && tg < 3 && enemySlots[tg].c) { // check target is a slot
                anim.enemyCard = enemySlots[tg].c;
                anim.enemyStart = enemySlots[tg].pos;
                targeted[tg] = true;
            }
            list.push_back(anim);
        }

        // animations untargeted enemy cards
        for (int i = 0; i < 3; ++i) {
            if (!enemySlots[i].c || targeted[i]) continue;
            ClashAnimation a;
            a.enemyCard = enemySlots[i].c;
            a.enemyStart = enemySlots[i].pos;
            list.push_back(a);
        }
        if (list.empty()) return; // no cards in action slots 


        
        //take a snapshot of the scene and copy use it as a texture so we dont need to redraw every time
        window.clear(sf::Color::Black);
        
        // Redraw the main things, hand isnt included 
        window.draw(cave);

        drawCharacter(window, font, playerPos, blue, "Player", p.getHealth(), playerShownHp,
                    playerMaxHp, p.getBlock(), playerIcons, iconTextures);
        drawCharacter(window, font, enemyPos, red, e[stage].getname(), e[stage].getHealth(),
                    enemyShownHp, e[stage].getMaxHealth(), e[stage].getBlock(), enemyIcons, iconTextures);

        for (int i = 0; i < 3; ++i) {
            drawSlot(window, font, enemySlots[i], red, false, false);
            drawSlot(window, font, playerSlots[i], blue, false, false);
        }
        drawBattleLog(window, font, battleLog);

        
        // Take snapshow 
        sf::Texture snapshot(window.getSize());
        snapshot.update(window);
        sf::Sprite background(snapshot);

        // scale snapshot correctly for diffrent res
        sf::Vector2f viewSize = window.getView().getSize();
        background.setScale({viewSize.x / static_cast<float>(snapshot.getSize().x), viewSize.y / static_cast<float>(snapshot.getSize().y)});
        background.setPosition(window.getView().getCenter() - viewSize / 2.f);


        const char* typeNames[4] = {"slash", "stab", "strike", "defend"};
        const float iconBig = 120.f;                       //icon size once it reaches the center
        const sf::Vector2f center(kGameW / 2.f, 320.f);
        sf::Clock clk;

        //one clash at a time
        for (ClashAnimation& a : list) {
            a.t = 0.f;  // start time at 0 
            clk.restart();

            while (window.isOpen() && a.t < 1.f) {
           
                a.t += clk.restart().asSeconds() / 1.f;   //1.5 = seconds per clash
                float t = std::min(a.t, 1.f); 
                float fly = std::min(t / 0.3f, 1.f);  
                bool showNumber = t >= 0.3f;                         //rest = hold with the number shown

                window.draw(background);   // show the snapshot of window

                //draws one icon flying from its slot to targetX, then the bold number under it
                auto drawSide = [&](card* c, sf::Vector2f start, float targetX) {
                    if (!c) return;

                    sf::Vector2f target(targetX, center.y);

                    sf::Vector2f pos = start + (target - start) * fly;

                    int type = c->getAttackType();

                    if (type >= 0 && type < 4) {
                        auto it = iconTextures.find(typeNames[type]);

                        if (it != iconTextures.end()) {
                            sf::Sprite icon(it->second);
                            icon.setPosition(pos - sf::Vector2f(60.f,60.f));
                            icon.setScale({120.f / it->second.getSize().x, 120.f / it->second.getSize().y });

                            window.draw(icon);
                        }
                    }

                    // show the attack value number after icon stopped moving 
                    if (showNumber) {
                        sf::Text number(font, std::to_string(c->getAttack()), 48);
                        number.setStyle(sf::Text::Bold);
                        number.setFillColor(sf::Color::White);
                        centerText(number, {pos.x, pos.y + 80.f});
                        number.setOutlineColor(sf::Color::Black);
                        number.setOutlineThickness(1.9f);
                        window.draw(number);

                    
                    }

                };                
                // draw cards side by side if there a two. otherwise draw in 
                bool both = a.playerCard && a.enemyCard;
                drawSide(a.playerCard, a.playerStart, both ? center.x - 90.f : center.x);
                drawSide(a.enemyCard,  a.enemyStart,  both ? center.x + 90.f : center.x);

                window.display();
            }
        }
    };

    const sf::Vector2f cardSize = kHandCardSize;
    const float cardStep = 75.f;   //distance between card left edges (reduce for more overlap)
    const float cardLift = 40.f;   //how far hovered card rises
    const float handY = 720.f - cardSize.y - 10.f;
    const float handCenterX = 450.f;  //hand sits between the energy circle and the turn button
 
    auto handStartX = [&]() {
        float w = cardStep * (static_cast<float>(hand.size()) - 1.f) + cardSize.x;
        return handCenterX - w / 2.f;
    };
 
    //checks which cards under the point (right to left)
    //to determine which card was clicked
    auto cardAt = [&](sf::Vector2f pt) {
        for (int i = static_cast<int>(hand.size()) - 1; i >= 0; --i) {
            sf::FloatRect r({handStartX() + i * cardStep, handY - cardLift}, {cardSize.x, cardSize.y + cardLift});
            if (r.contains(pt)) return i;
        }
        return -1;
    };
 
    //begin turn button
    const sf::Vector2f turnButtonPos(740.f, 610.f);
    const sf::Vector2f turnButtonSize(240.f, 70.f);
    sf::RectangleShape turnButton(turnButtonSize);
    turnButton.setPosition(turnButtonPos);
    turnButton.setOutlineThickness(3.f);
    turnButton.setOutlineColor(sf::Color::Black);
 
    //energy circle
    const float energyRadius = 50.f;
    const sf::Vector2f energyPos(40.f, 540.f + (70.f - energyRadius));
    sf::CircleShape energyCircle(energyRadius);
    energyCircle.setPosition(energyPos);
    energyCircle.setFillColor(sf::Color(255, 244, 163));  // pastel yellow
    energyCircle.setOutlineThickness(4.f);
    energyCircle.setOutlineColor(sf::Color(30, 30, 30));
 
    //card lift animation
    //each card remembers the raise height its @
    //every frame it moves a fraction of the way to where it should be
    std::map<card*, float> liftAmount;
    const float cardAnimSpeed = 18.f;  //increase num for faster
    sf::Clock clock;
 
    //card flight animation
    //playing a card = it flies from your hand and SLAMS! into the slot
    //right clicking a played card = returns to ur hand = animated to come back
    std::vector<FlyingCard> flights;
    const float slamTime = 0.32f;     //seconds for hand -> slot
    const float returnTime = 0.28f;   //seconds for slot -> hand
    const float arrowTime = 0.3f;     //seconds for a target arrow to draw out
 
    //true while this card is mid-flight back 2 ur hand
    //so hand skips drawing it so it isnt doubled
    auto isReturning = [&](card* c) {
        for (const FlyingCard& f : flights) {
            if (!f.toSlot && f.c == c) return true;
        }
        return false;
    };
    // icon manipulation
    while (window.isOpen()) {
        //wait until user does something
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            //MEW2 player is deadTHEN ignore all other clicks and key presses
            if (p.getHealth() <= 0) {
                continue;
            }
        
            //CHANGE
            //test keys for the health bar drain
            //DELETE THESE WHEN U LINK IT UP TO REAL DAMAGE
            //D = damages enemy, A = damage player, H = restores both 2 full
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {

                //test keys for the icons DELETE THESE TOO
                //E = adds the next icon to the enemy, P = adds it to the player, C = clears all icons
                if (!iconNames.empty() && (key->code == sf::Keyboard::Key::E || key->code == sf::Keyboard::Key::P)) {

                    std::vector<std::string>& target = (key->code == sf::Keyboard::Key::E) ? enemyIcons : playerIcons;
                    if (target.size() < 6) target.push_back(iconNames[nextTestIcon++ % iconNames.size()]);

                }
                if (key->code == sf::Keyboard::Key::C) {
                    std::cout<< "clear\n";
                    playerIcons.clear();
                    enemyIcons.clear();
                }
            }
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f m = window.mapPixelToCoords(click->position);
                if (click->button == sf::Mouse::Button::Left) {
                    if (turnButton.getGlobalBounds().contains(m)) {

                        bool isTargeting = false;
                        for ( Slot p : playerSlots){
                            if (p.target >=0){
                                isTargeting = true;
                                break;
                            }
                        }
                        

                        for (const Slot& s : playerSlots) {
                            if (s.target >= 0) {
                                isTargeting = true;
                                break;
                            }
                        }

                        if (!isTargeting) {
                            showTargetWarning = true;
                        } else {
                            showTargetWarning = false;

                            playClashes();
                            resolveTurn();
                            turnNumber++;
                        }

                    } else {
                        int c = cardAt(m);
                        int ps = slotAt(playerSlots, m);
                        int es = slotAt(enemySlots, m);
 
                        if (c != -1) {
                            //if this card was still gliding back to your hand just let it land instantly
                            card* clicked = hand[c];
                            flights.erase(std::remove_if(flights.begin(), flights.end(),
                                              [&](const FlyingCard& f) { return !f.toSlot && f.c == clicked; }),
                                          flights.end());
                            //clicking a card selects it (right click for deselect)
                            selectedCard = (c == selectedCard) ? -1 : c;
                            selectedSlot = -1;


                        } else if (ps != -1) {
                            if (playerSlots[ps].arriving) {
                                //card is still flying into this slot, ignore clicks on it

                            } else if (selectedCard != -1 && playerSlots[ps].c == nullptr && p.getEnergy() >= hand[selectedCard]->getCost()) {
                                //works out where the card is drawn right now (with its lift + grow)
                                //so the flight starts exactly from there
                                p.removEnergy(hand[selectedCard]->getCost());    //remove energy 
                                

                                card* played = hand[selectedCard];
                                if (played->getAttackType() == ATKTYPE::def){}
                                float lift = liftAmount[played];
                                sf::Vector2f sz = cardSize * (1.f + 0.1f * (lift / cardLift));
                                sf::Vector2f from(handStartX() + selectedCard * cardStep - (sz.x - cardSize.x) / 2.f,
                                                  handY - lift - (sz.y - cardSize.y));
                                flights.push_back(FlyingCard{played, true, ps, from, sz, 0.f});
                                liftAmount[played] = 0.f;  //so it starts at rest if it comes back later
 
                                //places the card into a box if it is empty
                                playerSlots[ps].c = played;
                                playerSlots[ps].arriving = true;  //slot looks empty until the card lands
                                hand.erase(hand.begin() + selectedCard);
                                selectedCard = -1;
                                selectedSlot = -1;
                            } else if (playerSlots[ps].c != nullptr) {
                                //selects a clicked filled box so u can attack enemy box
                                selectedSlot = (ps == selectedSlot) ? -1 : ps;
                                selectedCard = -1;
                            }
                        } else if (es != -1) {
                            //clicking an enemy slot selects it if ur holding a filled action box
                            if (selectedSlot != -1 && playerSlots[selectedSlot].c != nullptr) {
                                if (!(enemySlotSelected[es])) {
                                    playerSlots[selectedSlot].target = es;
                                    playerSlots[selectedSlot].arrowT = 0.f;  //arrow draws itself out again (also when re-aiming)
                                    //rmbr when this arrow was first drawn (re-aiming keeps its color)
                                    if (std::find(arrowOrder.begin(), arrowOrder.end(), selectedSlot) == arrowOrder.end()) {
                                        arrowOrder.push_back(selectedSlot);
                                    }

                                    //Resets currently selected player slot's targeted enemy slot. 
                                    enemySlotSelected[playerSlotTarget[selectedSlot]] = false;
                                    //Changes status of selected enemy slot to now being targeted.
                                    enemySlotSelected[es] = true;
                                    //Changes info of currently selected player slot to targeting selected enemy slot.
                                    playerSlotTarget[selectedSlot] = es;
                                    selectedSlot = -1;
                                }
                            }
                        } else {
                            selectedSlot = -1;  //clicked empty space
                            selectedCard = -1;
                        }
                    }
                } else if (click->button == sf::Mouse::Button::Right) {
                    //right clicking returns it to your hand n undoes the action box
                    int ps = slotAt(playerSlots, m);
                    if (ps != -1 && playerSlots[ps].c != nullptr && !playerSlots[ps].arriving) {
                        //card goes from the action slot back to its spot in your hand
                        card* returned = playerSlots[ps].c;
                        flights.push_back(FlyingCard{returned, false, ps, playerSlots[ps].pos, kSlotSize, 0.f});
                        liftAmount[returned] = 0.f;
                        hand.push_back(returned);
                        p.setEnergy(p.getEnergy() + playerSlots[ps].c->getCost());
                        //sort by card id (sorting the raw pointers would order by memory address)
                        std::sort(hand.begin(), hand.end(),
                                  [](card* a, card* b) { return a->iD() < b->iD(); });
                        playerSlots[ps].c = nullptr;
                        playerSlots[ps].target = -1;
                        playerSlots[ps].arrowT = 0.f;
                        arrowOrder.erase(std::remove(arrowOrder.begin(), arrowOrder.end(), ps), arrowOrder.end());
                        
                        //Resets status of enemy slot that right clicked player slot was targeting.
                        enemySlotSelected[playerSlotTarget[ps]] = false;
                        //Resets status of which enemy slot right clicked player slot was targeting.
                        playerSlotTarget[ps] = -1;

                        if (selectedSlot == ps) selectedSlot = -1;
                        selectedCard = -1;  //removes card selection
                    }
                }
            }
        }

        //hover state KEEP ORDER HERE
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        int hoveredCard = cardAt(mouse);
        bool overButton = turnButton.getGlobalBounds().contains(mouse);
        bool targeting = selectedSlot != -1 && playerSlots[selectedSlot].c != nullptr;
        int hoveredEnemySlot = targeting ? slotAt(enemySlots, mouse) : -1;
        int hoveredPlayerSlot = -1;  //hilight empty blue boxes while a card is selected
        if (selectedCard != -1) {
            int h = slotAt(playerSlots, mouse);
            if (h != -1 && playerSlots[h].c == nullptr) hoveredPlayerSlot = h;
        }
 
        //animate card lift
        float dt = std::min(clock.restart().asSeconds(), 0.05f);  //clamped so a lag spike doesnt jump
        float blend = 1.f - std::exp(-cardAnimSpeed * dt);        //frame rate independent easing
        for (int i = 0; i < static_cast<int>(hand.size()); ++i) {
            bool raisedNow = (i == hoveredCard || i == selectedCard);
            float liftTarget = raisedNow ? cardLift : 0.f;
            float& current = liftAmount[hand[i]];  //starts at 0 the first time a card is seen
            current += (liftTarget - current) * blend;
        }
 
        //animate flying cards
        for (std::size_t i = 0; i < flights.size();) {
            FlyingCard& f = flights[i];
            f.t += dt / (f.toSlot ? slamTime : returnTime);
            if (f.t >= 1.f) {
                if (f.toSlot) {
                    playerSlots[f.slot].arriving = false;  //landed: slot fills in
                }
                flights.erase(flights.begin() + static_cast<int>(i));
            } else {
                ++i;
            }
        }
 
        //animate target arrows drawing out from the player slot
        for (Slot& s : playerSlots) {
            if (s.c != nullptr && s.target != -1 && s.arrowT < 1.f) {
                s.arrowT = std::min(1.f, s.arrowT + dt / arrowTime);
            }
        }

        // ANIMATION
        //- animate health bar drain
        //green bar drops instantly, red ghost bar eases down behind it
        auto drain = [&](float& shown, int hp) {
            if (shown < hp) shown = static_cast<float>(hp);       //healing: ghost snaps up
            shown += (hp - shown) * (1.f - std::exp(-3.f * dt));  //damage: ghost eases down (3 = speed)
            if (std::abs(shown - hp) < 0.05f) shown = static_cast<float>(hp);
        };
        drain(playerShownHp, p.getHealth());
        drain(enemyShownHp, e[stage].getHealth());
        window.clear(sf::Color::Black);
        window.draw(cave);
 
        // CHANGE hint text to advise player
        std::string hint = "click a card in your hand to play it !";
        if (selectedCard != -1) {
            hint = "click one of your action boxes to play the card !";
        } else if (targeting) {
            hint = "click an enemy card to target it with yours !";
        }
        sf::Text hintText(font, hint, 20);
        hintText.setFillColor(sf::Color::White);
        hintText.setOutlineColor(sf::Color::Black);
        hintText.setOutlineThickness(3.f);
        hintText.setPosition({20.f, 15.f});
        window.draw(hintText);
        if (showTargetWarning) {

    // Black background behind warning
    sf::RectangleShape warningBox({700.f, 45.f});
    warningBox.setPosition({20.f, 15.f});
    warningBox.setFillColor(sf::Color::Black);
    warningBox.setOutlineThickness(2.f);
    warningBox.setOutlineColor(sf::Color::White);
    window.draw(warningBox);

    // Warning text
    sf::Text warningText(font, "Must target an opposing action slot!", 20);
    warningText.setFillColor(sf::Color::Red);
    warningText.setPosition({25.f, 15.f});
    centerText(warningText, {350.f, 32.f});
    window.draw(warningText);
}
        
 
        //drawing characters (status icons come from the real poison/madness/burning/bleed/block values)
        drawCharacter(window, font, playerPos, blue, "Player", p.getHealth(), playerShownHp, playerMaxHp,p.getBlock(),
                      playerIcons, iconTextures);
        drawCharacter(window, font, enemyPos, red, e[stage].getname(), e[stage].getHealth(), enemyShownHp, e[stage].getMaxHealth(),e[stage].getBlock(),
                      enemyIcons, iconTextures);
        //action slots
        for (int i = 0; i < 3; ++i) {
            drawSlot(window, font, enemySlots[i], red, false, i == hoveredEnemySlot);
            drawSlot(window, font, playerSlots[i], blue, i == selectedSlot, i == hoveredPlayerSlot);
        
        }
 
        //drawing your hand
        //show order normal cards < selected card < hovered card
        float startX = handStartX();
        for (int pass = 0; pass < 3; ++pass) {
            for (int i = 0; i < static_cast<int>(hand.size()); ++i) {
                bool isHovered = (i == hoveredCard);
                bool isSelected = (i == selectedCard);
                int priority = isHovered ? 2 : (isSelected ? 1 : 0);
                if (priority != pass) continue;
                if (isReturning(hand[i])) continue;  //its flying back, drawn below instead
 
                bool raised = isHovered || isSelected;
                float y = handY - liftAmount[hand[i]];  //animated height instead of a hard jump
 
                //card grows up to 10% bigger as it rises
                //grows upwards so the bottom edge stays put
                float t = liftAmount[hand[i]] / cardLift;  //0 = resting, 1 = fully raised
                float scale = 1.f + 0.1f * t;
                sf::Vector2f size = cardSize * scale;
                float top = y - (size.y - cardSize.y);
 
                //rounded corners (size, corner radius, points per corner)
                RoundedRectangle cardShape(size, 5.f, 8);
                cardShape.setPosition({startX + i * cardStep - (size.x - cardSize.x) / 2.f, top});
 
                //background art for this card (random pick, stays with the card id)
                //stretched 2 cards current animated size
                const sf::Texture& tex = cardTextures[bgFor(hand[i])];
                sf::Sprite art(tex);
                art.setPosition(cardShape.getPosition());
                art.setScale({size.x / static_cast<float>(tex.getSize().x),
                              size.y / static_cast<float>(tex.getSize().y)});
                //tint keeps the hover/selected feedback (white = full brightness)
                art.setColor(isSelected ? sf::Color(255, 255, 235)
                                        : (isHovered ? sf::Color(235, 235, 235) : sf::Color(210, 210, 210)));
                window.draw(art);
 
                //the rounded shape now only draws the outline on top
                cardShape.setFillColor(sf::Color::Transparent);
                cardShape.setOutlineThickness(isSelected ? 6.f : (isHovered ? 5.f : 3.f));
                cardShape.setOutlineColor(raised ? sf::Color(255, 200, 40) : sf::Color(30, 30, 30));
                window.draw(cardShape);
 
                float centerX = startX + i * cardStep + cardSize.x / 2.f;
                // drawing text on the cards

                // card name (top of card), shrunk so long names stay inside the card
                sf::Text nameText(font, hand[i]->getName(), 20);
                nameText.setFillColor(sf::Color::Black);
                centerText(nameText, {centerX, top + 25.f});
                shrinkToFit(nameText, cardSize.x - 16.f);
                window.draw(nameText);
 
                // // card id (just below the name)
                // sf::Text idText(font, "ID: " + std::to_string(hand[i]->iD()), 14);
                // idText.setFillColor(sf::Color(60, 60, 60));
                // centerText(idText, {centerX, top + 50.f});
                // window.draw(idText);
 
                // attack value (below the id)
                sf::Text attackDmg(font, "value: " + std::to_string(hand[i]->getAttack()), 14);
                attackDmg.setFillColor(sf::Color(60, 60, 60));
                centerText(attackDmg, {centerX, top + 70.f});
                window.draw(attackDmg);

                // attack type
                if (hand[i]->getAttackType() == ATKTYPE::def) {
                    sf::Text attackType(font,"Type: defend", 14);
                    attackType.setFillColor(sf::Color(60, 60, 60));
                    centerText(attackType, {centerX, top + 90.f});
                    window.draw(attackType);
                } else {
                    sf::Text attackType(font,"Type: attack", 14);
                    attackType.setFillColor(sf::Color(60, 60, 60));
                    centerText(attackType, {centerX, top + 90.f});
                    window.draw(attackType);
                }

                // Energy Cost
                sf::Text energyCost(font, "Energy: " + std::to_string(hand[i]->getCost()), 14);
                energyCost.setFillColor(sf::Color(60, 60, 60));
                centerText(energyCost, {centerX, top + 110.f});
                window.draw(energyCost);

                // special effect
                if (hand[i]->getProperty() == CardProperty::none) { // drawing on multiple lines to show card does nothing special

                    sf::Text effectType(font, "Nothing", 14);
                    effectType.setFillColor(sf::Color(60, 60, 60));
                    centerText(effectType, {centerX, top + 130.f});
                    window.draw(effectType);
                    sf::Text effectType2(font, "Special", 14);
                    effectType2.setFillColor(sf::Color(60, 60, 60));
                    centerText(effectType2, {centerX, top + 150.f});
                    window.draw(effectType2);

                } else if (hand[i]->getProperty() == CardProperty::heal) { // draws the amount of healing recieved

                    sf::Text effectType(font, "Heal " + std::to_string(hand[i]->getPropertyVal()) + "hp", 14);
                    effectType.setFillColor(sf::Color(60, 60, 60));
                    centerText(effectType, {centerX, top + 130.f});
                    window.draw(effectType);

                } else if (hand[i]->getProperty() == CardProperty::draw) { // draws the amount of draws the card does

                    sf::Text effectType(font, "Draw: " + std::to_string(hand[i]->getPropertyVal()), 14);
                    effectType.setFillColor(sf::Color(60, 60, 60));
                    centerText(effectType, {centerX, top + 130.f});
                    window.draw(effectType);

                } else if (hand[i]->getProperty() == CardProperty::doMadness) { // draws trigger and madness on seperate lines

                    sf::Text effectType(font, "Trigger", 14);
                    effectType.setFillColor(sf::Color(60, 60, 60));
                    centerText(effectType, {centerX, top + 130.f});
                    window.draw(effectType);
                    sf::Text effectType2(font, "Madness", 14);
                    effectType2.setFillColor(sf::Color(60, 60, 60));
                    centerText(effectType2, {centerX, top + 150.f});
                    window.draw(effectType2);

                } else if (hand[i]->getProperty() == CardProperty::doStatus) { // draws Poison and Damage on seperate lines
                    if (hand[i]->getPropertyVal() == 1) {
                        sf::Text effectType(font, "Posion", 14);
                        effectType.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType, {centerX, top + 130.f});
                        window.draw(effectType);
                        sf::Text effectType2(font, "Damage", 14);
                        effectType2.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType2, {centerX, top + 150.f});
                        window.draw(effectType2);
                    } else if (hand[i]->getPropertyVal() == 2) { // draws Madness and Damage on seperate lines
                        sf::Text effectType(font, "Madness", 14);
                        effectType.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType, {centerX, top + 130.f});
                        window.draw(effectType);
                        sf::Text effectType2(font, "Damage", 14);
                        effectType2.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType2, {centerX, top + 150.f});
                        window.draw(effectType2);
                    } else if (hand[i]->getPropertyVal() == 3) { // draws Bleeding and Damage on seperate lines
                        sf::Text effectType(font, "Bleeding", 14);
                        effectType.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType, {centerX, top + 130.f});
                        window.draw(effectType);
                        sf::Text effectType2(font, "Damage", 14);
                        effectType2.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType2, {centerX, top + 150.f});
                        window.draw(effectType2);
                    } else if (hand[i]->getPropertyVal() == 4) { // draws Burning and Damage on seperate lines
                        sf::Text effectType(font, "Burning", 14);
                        effectType.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType, {centerX, top + 130.f});
                        window.draw(effectType);
                        sf::Text effectType2(font, "Damage", 14);
                        effectType2.setFillColor(sf::Color(60, 60, 60));
                        centerText(effectType2, {centerX, top + 150.f});
                        window.draw(effectType2);
                    }


                }
            }
        }
 
        //flying cards (drawn over the hand and slots)
        for (const FlyingCard& f : flights) {
            float t = std::min(f.t, 1.f);
            sf::Vector2f fromCenter = f.fromPos + f.fromSize / 2.f;
            sf::Vector2f toCenter, toSize;
            sf::Color tint, outlineColor;
            float outlineThickness, pr, bump;
 
            if (f.toSlot) {
                //slam so its like a quick start then it speeds up into the slot
                //bump makes the card bigger toward the camera mid-flight then go back down
                toSize = kSlotSize;
                toCenter = playerSlots[f.slot].pos + kSlotSize / 2.f;
                pr = 0.25f * t + 0.75f * t * t * t;
                bump = 1.f + 0.35f * std::sin(kPi * t);
                tint = sf::Color(255, 255, 235);
                outlineColor = sf::Color(255, 200, 40);
                outlineThickness = 5.f;
            } else {
                //return js makes it return to ur hand w no bump
                auto it = std::find(hand.begin(), hand.end(), f.c);
                if (it == hand.end()) continue;
                int idx = static_cast<int>(it - hand.begin());
                toSize = cardSize;
                toCenter = {startX + idx * cardStep + cardSize.x / 2.f, handY + cardSize.y / 2.f};
                pr = easeOutCubic(t);
                bump = 1.f + 0.15f * std::sin(kPi * t);
                tint = sf::Color(210, 210, 210);
                outlineColor = sf::Color(30, 30, 30);
                outlineThickness = 3.f;
            }
 
            //card scales from the center
            sf::Vector2f size = (f.fromSize + (toSize - f.fromSize) * pr) * bump;
            sf::Vector2f center = fromCenter + (toCenter - fromCenter) * pr;
            drawFlyingCard(window, font, cardTextures[bgFor(f.c)], f.c->getName(), center - size / 2.f, size,
                           tint, outlineColor, outlineThickness);
        }
 
        //energy circle
        window.draw(energyCircle);
        sf::Text energyText(font, std::to_string(p.getEnergy()) + "/" + std::to_string(maxEnergy),
                            static_cast<unsigned int>(energyRadius * 38.f / 70.f));
        energyText.setFillColor(sf::Color::Black);
        centerText(energyText, energyPos + sf::Vector2f(energyRadius, energyRadius));
        window.draw(energyText);
 
        //begin turn button
        turnButton.setFillColor(overButton ? sf::Color(255, 255, 255) : sf::Color(235, 235, 235));
        window.draw(turnButton);
        sf::Text turnText(font, " Begin Turn \n      " + std::to_string(turnNumber), 28);
        turnText.setFillColor(sf::Color::Black);
        centerText(turnText, turnButtonPos + turnButtonSize / 2.f);
        window.draw(turnText);
 
        //arrows in drawn order (yellow, red, orange)
        for (std::size_t k = 0; k < arrowOrder.size(); ++k) {
            const Slot& s = playerSlots[arrowOrder[k]];
            if (s.c != nullptr && s.target != -1) {
                sf::Vector2f from(s.pos.x + kSlotSize.x / 2.f, s.pos.y - 2.f);
                sf::Vector2f to(enemySlots[s.target].pos.x + kSlotSize.x / 2.f,
                                enemySlots[s.target].pos.y - 4.f);
                drawArcArrow(window, from, to, arrowColors[k % 3], easeOutCubic(s.arrowT));  //eased so it shoots out fast then settles
            }
        }
 
        //battle log goes last //do not move this it needs to go last
        drawBattleLog(window, font, battleLog);

        //except for the game over screen
        //which covers everything
        //new last thing
        //dont move
        //final last
        if (p.getHealth() <= 0) {
            window.draw(gameOverScreen);

            sf::Text gameOverText(font, "GAME OVER", 120);
            gameOverText.setFillColor(sf::Color::White);
            gameOverText.setOutlineColor(sf::Color::Black);
            gameOverText.setOutlineThickness(5.f);
            centerText(gameOverText, {kWindowW / 2.f, kWindowH / 2.f});
            window.draw(gameOverText);
        }

        window.display();
    }
    
    return 0;
}
*/
