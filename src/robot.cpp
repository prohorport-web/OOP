#include "robot.h"
#include <algorithm>
#include <stdexcept>

namespace {
    const int INTERACT_ENERGY_COST = 10;
}

Robot::Robot(std::string robotName, int startHealth, int startEnergy, int startDamage, bool enemy, Vectors startPosition)
    : name(std::move(robotName)),
    health(startHealth),
    maxHealth(startHealth),
    attack(startDamage),
    energy(startEnergy),
    maxEnergy(startEnergy),
    currentExp(0),
    expToNextRank(50),
    pendingRankUps(0),
    isEnemy(enemy),
    position(startPosition) {
    if (validateState() == false) {
        throw std::invalid_argument("Invalid robot parameters");
    }
}

bool Robot::validateState() const {
    if (health < 0 || health > maxHealth) {
        return false;
    }
    if (energy < 0 || energy > maxEnergy) {
        return false;
    }
    if (attack < 0 || currentExp < 0 || expToNextRank <= 0) {
        return false;
    }
    return true;
}

void Robot::removeExpiredStatuses() {
    statuses.erase(
        std::remove_if(statuses.begin(), statuses.end(),
            [](const std::unique_ptr<InterfaceStatus>& status) { return status->isExpired(); }),
        statuses.end());
}

std::string Robot::getName() const {
    return name;
}

int Robot::getHealth() const {
    return health;
}

int Robot::getMaxHealth() const {
    return maxHealth;
}

int Robot::getAttack() const {
    return attack;
}

int Robot::getEnergy() const {
    return energy;
}

int Robot::getMaxEnergy() const {
    return maxEnergy;
}

int Robot::getCurrentExp() const {
    return currentExp;
}

int Robot::getExpToNextRank() const {
    return expToNextRank;
}

bool Robot::getIsEnemy() const {
    return isEnemy;
}

Vectors Robot::getPosition() const {
    return position;
}

bool Robot::isAlive() const {
    return health > 0;
}

bool Robot::isOpponentOf(const Robot& other) const {
    return isEnemy != other.isEnemy;
}

void Robot::setPosition(Vectors newPosition) {
    position = newPosition;
}

bool Robot::takeDamage(int damagePoints) {
    if (damagePoints < 0) {
        return false;
    }

    int finalDamage = damagePoints;
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        finalDamage = status->absorbDamage(finalDamage);
    }

    health = std::max(health - finalDamage, 0);
    return true;
}

bool Robot::heal(int healPoints) {
    if (healPoints < 0) {
        return false;
    }
    health = std::min(health + healPoints, maxHealth);
    return true;
}

bool Robot::healEnergy(int energyPoints) {
    if (energyPoints < 0) {
        return false;
    }
    energy = std::min(energy + energyPoints, maxEnergy);
    return true;
}

bool Robot::spendEnergy(int energyPoints) {
    if (energyPoints < 0 || energy < energyPoints) {
        return false;
    }
    energy = energy - energyPoints;
    return true;
}

bool Robot::addExp(int expPoints) {
    if (expPoints < 0 || isEnemy) {
        return false;
    }

    currentExp = currentExp + expPoints;
    while (currentExp >= expToNextRank) {
        currentExp = currentExp - expToNextRank;
        applyRankStats();
        pendingRankUps = pendingRankUps + 1;
    }
    return true;
}

void Robot::applyRankStats() {
    maxHealth = maxHealth + 10;
    health = health + 10;
    attack = attack + 5;
    expToNextRank = expToNextRank + 20;
}

void Robot::increaseRank(int ranksCount) {
    for (int i = 0; i < ranksCount; i++) {
        applyRankStats();
    }
}

bool Robot::hasPendingRankUp() const {
    return pendingRankUps > 0;
}

int Robot::getPendingRankUps() const {
    return pendingRankUps;
}

bool Robot::restoreStats(int newHealth, int newMaxHealth, int newEnergy, int newMaxEnergy,
    int newAttack, int newExp, int newExpToNextRank, int newPendingRankUps) {
    int oldHealth = health, oldMaxHealth = maxHealth, oldEnergy = energy, oldMaxEnergy = maxEnergy;
    int oldAttack = attack, oldExp = currentExp, oldExpToNextRank = expToNextRank;

    health = newHealth;
    maxHealth = newMaxHealth;
    energy = newEnergy;
    maxEnergy = newMaxEnergy;
    attack = newAttack;
    currentExp = newExp;
    expToNextRank = newExpToNextRank;

    if (validateState() == false || newPendingRankUps < 0) {
        health = oldHealth;
        maxHealth = oldMaxHealth;
        energy = oldEnergy;
        maxEnergy = oldMaxEnergy;
        attack = oldAttack;
        currentExp = oldExp;
        expToNextRank = oldExpToNextRank;
        return false;
    }
    pendingRankUps = newPendingRankUps;
    return true;
}

void Robot::prepareForNewLevel(Vectors newPosition) {
    energy = maxEnergy;
    statuses.clear();
    skillSet.resetCooldowns();
    position = newPosition;
}

bool Robot::consumeRankUp() {
    if (pendingRankUps <= 0) {
        return false;
    }
    pendingRankUps = pendingRankUps - 1;
    return true;
}

bool Robot::interact(Robot& transferred) {
    if (spendEnergy(INTERACT_ENERGY_COST) == false) {
        return false;
    }

    if (isOpponentOf(transferred)) {
        transferred.takeDamage(attack);
        addExp(10);
    }
    else {
        transferred.heal(attack);
    }
    return true;
}

SkillSet& Robot::getSkillSet() {
    return skillSet;
}

const SkillSet& Robot::getSkillSet() const {
    return skillSet;
}

bool Robot::useSkill(int skillIndex, const SkillContext& context) {
    InterfaceSkill* skill = skillSet.get(skillIndex);
    if (skill == nullptr) {
        return false;
    }

    if (canUseSkill() == false) {
        for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
            status->onSkillAttempt();
        }
        removeExpiredStatuses();
        return false;
    }

    return skill->use(*this, context);
}

void Robot::addStatus(std::unique_ptr<InterfaceStatus> status) {
    if (status == nullptr) {
        return;
    }

    for (const std::unique_ptr<InterfaceStatus>& existing : statuses) {
        if (existing->getName() == status->getName()) {
            existing->stack(*status);
            return;
        }
    }
    statuses.push_back(std::move(status));
}

void Robot::startTurn() {
    for (size_t i = 0; i < statuses.size(); i++) {
        statuses[i]->onTurnStart(*this);
    }
    removeExpiredStatuses();
}

void Robot::endTurn() {
    skillSet.tickCooldowns();
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        status->onTurnEnd();
    }
    removeExpiredStatuses();
}

bool Robot::hasStatus(const std::string& statusName) const {
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        if (status->getName() == statusName) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> Robot::getStatusTexts() const {
    std::vector<std::string> texts;
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        texts.push_back(status->serialize());
    }
    return texts;
}

std::vector<std::string> Robot::getStatusNames() const {
    std::vector<std::string> names;
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        names.push_back(status->getName());
    }
    return names;
}

bool Robot::canMove() const {
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        if (status->preventMove()) {
            return false;
        }
    }
    return true;
}

bool Robot::canUseSkill() const {
    for (const std::unique_ptr<InterfaceStatus>& status : statuses) {
        if (status->preventSkill()) {
            return false;
        }
    }
    return true;
}