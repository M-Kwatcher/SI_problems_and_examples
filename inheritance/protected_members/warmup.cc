#include <iostream>
#include <string>

class PlayerCharacter {
 public:
  PlayerCharacter(std::string name, int health, int id)
      : name_(name), health_(health), secret_id_(id) {}

 protected:
  std::string name_;
  int health_;

 private:
  int secret_id_;
};

class Wizard : public PlayerCharacter {
 public:
  Wizard(std::string name, int health, int id, int mana)
      : name_(name), health_(health), secret_id_(id), mana_(mana) {}

  void CastSpell() {
    mana_ -= 10;
    std::cout << name_ << " (ID: " << secret_id_
              << ") casts a spell! Health: " << health_ << "\n";
  }

 private:
  int mana_;
};

int main() {
  Wizard merlin("Merlin", 100, 42, 50);

  merlin.CastSpell();
  merlin.health_ += 20;

  return 0;
}