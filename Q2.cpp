#include <stdio.h>

int assistAtPlanet(int planet, int totalPlanets, int assists[], int assistsCount) {
    for (int i = 0; i < assistsCount; ++i)
        if (assists[i] == planet) return 1;
    return 0;
}


int calculateFuel(int fuel, int consumption, int recharge, int solarBonus,
                  int planet, int totalPlanets, int assists[], int assistsCount) {
    if (fuel <= 0) {
        printf("Planet %d: Fuel Remaining = 0 (exhausted before visiting)\n", planet);
        return 0;
    }
    if (planet > totalPlanets) {
        printf("Journey completed with fuel remaining = %d\n", fuel);
        return 1;
    }

    fuel -= consumption;
    if (fuel < 0) fuel = 0;

    if (assistAtPlanet(planet, totalPlanets, assists, assistsCount)) {
        fuel += recharge;
    }

    if (planet % 4 == 0) fuel += solarBonus;

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    if (fuel <= 0) return 0;

    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets, assists, assistsCount);
}

int main() {
    int initialFuel = 1000;
    int consumption = 200;
    int recharge = 50;
    int solarBonus = 150;
    int totalPlanets = 6;
    int assists[] = {2, 5};
    int success = calculateFuel(initialFuel, consumption, recharge, solarBonus, 1, totalPlanets, assists, 2);
    if (success) printf("Mission can complete the journey.\n");
    else printf("Mission failed (ran out of fuel).\n");
    return 0;
}

