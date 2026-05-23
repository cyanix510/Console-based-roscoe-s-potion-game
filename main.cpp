#ifndef RANDOM_MT_H
#define RANDOM_MT_H

#include <chrono>
#include <random>

// This header-only Random namespace implements a self-seeding Mersenne Twister.
// Requires C++17 or newer.
// It can be #included into as many code files as needed (The inline keyword avoids ODR violations)
// Freely redistributable, courtesy of learncpp.com (https://www.learncpp.com/cpp-tutorial/global-random-numbers-random-h/)
namespace Random
{
	// Returns a seeded Mersenne Twister
	// Note: we'd prefer to return a std::seed_seq (to initialize a std::mt19937), but std::seed can't be copied, so it can't be returned by value.
	// Instead, we'll create a std::mt19937, seed it, and then return the std::mt19937 (which can be copied).
	inline std::mt19937 generate()
	{
		std::random_device rd{};

		// Create seed_seq with clock and 7 random numbers from std::random_device
		std::seed_seq ss{
			static_cast<std::seed_seq::result_type>(std::chrono::steady_clock::now().time_since_epoch().count()),
				rd(), rd(), rd(), rd(), rd(), rd(), rd() };

		return std::mt19937{ ss };
	}

	// Here's our global std::mt19937 object.
	// The inline keyword means we only have one global instance for our whole program.
	inline std::mt19937 mt{ generate() }; // generates a seeded std::mt19937 and copies it into our global object

	// Generate a random int between [min, max] (inclusive)
        // * also handles cases where the two arguments have different types but can be converted to int
	inline int get(int min, int max)
	{
		return std::uniform_int_distribution{min, max}(mt);
	}

	// The following function templates can be used to generate random numbers in other cases

	// See https://www.learncpp.com/cpp-tutorial/function-template-instantiation/
	// You can ignore these if you don't understand them

	// Generate a random value between [min, max] (inclusive)
	// * min and max must have the same type
	// * return value has same type as min and max
	// * Supported types:
	// *    short, int, long, long long
	// *    unsigned short, unsigned int, unsigned long, or unsigned long long
	// Sample call: Random::get(1L, 6L);             // returns long
	// Sample call: Random::get(1u, 6u);             // returns unsigned int
	template <typename T>
	T get(T min, T max)
	{
		return std::uniform_int_distribution<T>{min, max}(mt);
	}

	// Generate a random value between [min, max] (inclusive)
	// * min and max can have different types
        // * return type must be explicitly specified as a template argument
	// * min and max will be converted to the return type
	// Sample call: Random::get<std::size_t>(0, 6);  // returns std::size_t
	// Sample call: Random::get<std::size_t>(0, 6u); // returns std::size_t
	// Sample call: Random::get<std::int>(0, 6u);    // returns int
	template <typename R, typename S, typename T>
	R get(S min, T max)
	{
		return get<R>(static_cast<R>(min), static_cast<R>(max));
	}
}

#endif
/*Welcome to Roscoe's potion emporium!
Enter your name: Alex
Hello, Alex, you have 85 gold.

Here is our selection for today:
0) healing costs 20
1) mana costs 30
2) speed costs 12
3) invisibility costs 50
Enter the number of the potion you'd like to buy, or 'q' to quit: a
That is an invalid input.  Try again: 3
You purchased a potion of invisibility.  You have 35 gold left.

Here is our selection for today:
0) healing costs 20
1) mana costs 30
2) speed costs 12
3) invisibility costs 50
Enter the number of the potion you'd like to buy, or 'q' to quit: 4
That is an invalid input.  Try again: 2
You purchased a potion of speed.  You have 23 gold left.

Here is our selection for today:
0) healing costs 20
1) mana costs 30
2) speed costs 12
3) invisibility costs 50
Enter the number of the potion you'd like to buy, or 'q' to quit: 2
You purchased a potion of speed.  You have 11 gold left.

Here is our selection for today:
0) healing costs 20
1) mana costs 30
2) speed costs 12
3) invisibility costs 50
Enter the number of the potion you'd like to buy, or 'q' to quit: 4
You can not afford that.

Here is our selection for today:
0) healing costs 20
1) mana costs 30
2) speed costs 12
3) invisibility costs 50
Enter the number of the potion you'd like to buy, or 'q' to quit: q

Your inventory contains: 
2x potion of speed
1x potion of invisibility
You escaped with 11 gold remaining.

Thanks for shopping at Roscoe's potion emporium!*/
#include <iostream>
#include <string>
#include <limits>
class Player{
    std::string_view itemName[4]
        {
            "Healing Potion",
            "Mana Potion",
            "Speed Potion",
            "Invisibility Potion"
        };
    std::string name {};
    int money {Random::get(80, 120)};
    int itemList[4]
    {
    };
public:
    
    void addItem(int item)
    {itemList[item] += 1;
    std::cout << std::endl << "You purchased a " << itemName[item] << ". " << money << " gold left";}
    
    void payMoney(int cost)
    {money -= cost;}
    
    void printItemList(){
        
        std::cout << std::endl << "You escaped with " << money << " gold. You have: ";
        int io = 0;
        for (int a : itemList)
        {
            if (a != 0){
                std::cout << std::endl << a << "x " << itemName[io];
            }
            io += 1;
        }
        
    }
    
    int getMoney()
    {return money;}
    
    void askName()
    {
        std::cout << std::endl << "Enter your name: ";
        std::getline (std::cin >> std::ws, name);
        std::cout << std::endl << "Hello, " << name << ", you have " << money << " gold.";
    }
};

int main()
{
    char a{};
    int itemPriceList[4]
    {
        20,
        30,
        12,
        50
    };
    Player player{};
    std::cout << "Welcome to Roscoe's potion emporium!";
    player.askName();
    while (a != 'q' and player.getMoney() > 12)
    {
     std::cout << std::endl << "Here is our selection for today: "
                        << std::endl << "1) Healing Potion      :: 20"
                        << std::endl << "2) Mana Potion         :: 30"
                        << std::endl << "3) Speed Potion        :: 12"
                        << std::endl << "4) Invisibiity Potion  :: 50";
      std::cout << std::endl << "Enter the number of the potion you'd like to buy, or 'q' to quit: ";
      std::cin >> a;
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      
      if (a == 'q')
      {
          break;
      }
      int choice = static_cast<int>(a) - 49;
      if (player.getMoney() >= itemPriceList[choice])
      {
          if (choice <= 3 and choice >= 0){
      player.payMoney(itemPriceList[choice]);
      player.addItem(choice);}
      
      }
      else{std::cout <<std::endl << "You don't have enough money!";}
      std::cout <<  std::endl << std::endl;
    }
    std::cout << std::endl;
    player.printItemList();
    std::cout << std::endl << std::endl << "Thanks for shopping at Roscoe's potion emporium!";
    return 0;
}