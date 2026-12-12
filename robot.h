#pragma once
#include <memory>
#include <string>
#include <vector>
#include "skill_set.h"
#include "status_interface.h"
#include "vectors.h"

class Field;

class Robot {
public:
    Robot(std::string robotName, int startHealth, int startEnergy, int startDamage, bool enemy, Vectors startPosition);

    std::string getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getAttack() const;
    int getCurrentExp() const;
    int getExpToNextRank() const;
    bool getIsEnemy() const;
    bool isAlive() const;
    bool isOpponentOf(const Robot& other) const;
    Vectors getPosition() const;

    void setPosition(Vectors newPosition);
    bool takeDamage(int damageAmount);
    bool heal(int healPoints);
    bool healEnergy(int energyPoints);
    bool spendEnergy(int energyPoints);
    bool addExp(int expPoints);
    bool consumeRankUp();
    bool hasPendingRankUp() const;
    int getPendingRankUps() const;
    void increaseRank(int ranksCount);
    bool restoreStats(int newHealth, int newMaxHealth, int newEnergy, int newMaxEnergy,
                      int newAttack, int newExp, int newExpToNextRank, int newPendingRankUps);
    void prepareForNewLevel(Vectors newPosition);
    bool interact(Robot& transferred);

    SkillSet& getSkillSet();
    const SkillSet& getSkillSet() const;
    bool useSkill(int skillIndex, const SkillContext& context);

    void addStatus(std::unique_ptr<InterfaceStatus> status);
    void startTurn();
    void endTurn();

    std::vector<std::string> getStatusTexts() const;
    std::vector<std::string> getStatusNames() const;

    bool hasStatus(const std::string& statusName) const;
    bool canMove() const;
    bool canUseSkill() const;

private:
    std::string name;
    int health;
    int maxHealth;
    int attack;
    int energy;
    int maxEnergy;
    int currentExp;
    int expToNextRank;
    int pendingRankUps;
    bool isEnemy;
    Vectors position;
    SkillSet skillSet;
    std::vector<std::unique_ptr<InterfaceStatus>> statuses;

    bool validateState() const;
    void applyRankStats();
    void removeExpiredStatuses();
};