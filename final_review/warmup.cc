#include <iostream>
#include <string>
#include <vector>

class PlayerCharacter {
 public:
  PlayerCharacter(std::string name, int health)
      : name_(name), health_(health) {}

  void Attack(int damage) {
    std::cout << name_ << " swings weapon for " << damage << " damage!\n";
  }

  int GetHealth() const {
    return health_;
  }

 protected:
  std::string name_;
  int health_;
};

class Wizard : PlayerCharacter {
 public:
  Wizard(std::string name, int health, int mana)
      : PlayerCharacter(name, health), mana_(mana) {}

  void Attack(double mana_cost) {
    mana_ -= static_cast<int>(mana_cost);
    std::cout << name_ << " casts fireball using " << mana_cost << " mana!\n";
  }

  void InspectAlly(const PlayerCharacter& ally) const {
    std::cout << "Ally HP: " << ally.health_ << "\n";
  }

 private:
  int mana_;
};

int TotalPartyHealth(const std::vector<int>& hp_list, size_t index = 0) {
  if (index + 1 >= hp_list.size()) {
    return 0;
  }
  return hp_list[index] + TotalPartyHealth(hp_list, index + 1);
}

int main() {
  Wizard merlin("Merlin", 100, 50);
  Wizard gandalf("Gandalf", 120, 80);

  merlin.Attack(15);
  merlin.InspectAlly(gandalf);
  std::cout << "Merlin HP: " << merlin.GetHealth() << "\n";

  std::vector<int> party_hp = {100, 120, 85};
  std::cout << "Total Party HP: " << TotalPartyHealth(party_hp) << "\n";

  return 0;
}