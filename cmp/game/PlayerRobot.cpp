#include "PlayerRobot.h"

PlayerRobot::PlayerRobot(int speed) : Robot(Belonging::Player, speed) {}

void PlayerRobot::addItem(std::unique_ptr<Item> item) { inventory.add(std::move(item)); }

std::size_t PlayerRobot::getItemCount() const { return inventory.count(); }

const Item& PlayerRobot::getItem(std::size_t index) const { return inventory.get(index); }

void PlayerRobot::useItem(std::size_t index) { inventory.take(index)->use(*this); }
