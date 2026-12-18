#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Plant {
public:
    string name;
    int wateringInterval;
    int sunlightNeed;
    int fertilizerCycle;

    Plant() {
        name = "";
        wateringInterval = 1;
        sunlightNeed = 0;
        fertilizerCycle = 1;
    }

    Plant& setWatering(int days) {
        if (days <= 0) {
            throw invalid_argument("Watering interval must be greater than 0.");
        }
        wateringInterval = days;
        return *this;
    }

    Plant& setSunlight(int hours) {
        if (hours < 0 || hours > 12) {
            throw invalid_argument("Sunlight hours must be between 0 and 12.");
        }
        sunlightNeed = hours;
        return *this;
    }

    Plant& setFertilizer(int days) {
        if (days <= 0) {
            throw invalid_argument("Fertilizer cycle must be greater than 0.");
        }
        fertilizerCycle = days;
        return *this;
    }
};

class Garden {
public:
    Plant plants[10];
    int count;

    Garden() {
        count = 0;
    }

    void addPlant(const Plant& p) {
        if (count >= 10) {
            cout << "Garden is full. Cannot add more plants.\n";
            return;
        }
        plants[count] = p;
        count++;
    }
};

class CareScheduler {
public:
    void showDailyCare(const Garden& garden, int day) {
        cout << "\n===== Plant Care for Day " << day << " =====\n";

        bool anyCare = false;

        for (int i = 0; i < garden.count; i++) {
            const Plant& p = garden.plants[i];
            bool needsWater = (day % p.wateringInterval == 0);
            bool needsFertilizer = (day % p.fertilizerCycle == 0);

            if (needsWater || needsFertilizer) {
                anyCare = true;
                cout << "\nPlant: " << p.name << '\n';

                if (needsWater) {
                    cout << "- Watering required\n";
                }
                if (needsFertilizer) {
                    cout << "- Fertilizer required\n";
                }
            }
        }

        if (!anyCare) {
            cout << "No plant care is required today.\n";
        }
    }

    void checkSunlightPlacement(const Garden& garden, int availableSunlight) {
        cout << "\n===== Sunlight Placement Check =====\n";

        for (int i = 0; i < garden.count; i++) {
            const Plant& p = garden.plants[i];

            if (p.sunlightNeed > availableSunlight) {
                cout << "Warning: " << p.name
                     << " needs " << p.sunlightNeed
                     << " hours of sunlight, but only "
                     << availableSunlight << " hours are available.\n";
            } else {
                cout << p.name << ": Placement is suitable.\n";
            }
        }
    }
};

int main() {
    try {
        Garden garden;

        Plant rose;
        rose.name = "Rose";
        rose.setWatering(2).setSunlight(6).setFertilizer(15);

        Plant tulsi;
        tulsi.name = "Tulsi";
        tulsi.setWatering(1).setSunlight(4).setFertilizer(10);

        Plant aloeVera;
        aloeVera.name = "Aloe Vera";
        aloeVera.setWatering(5).setSunlight(8).setFertilizer(30);

        garden.addPlant(rose);
        garden.addPlant(tulsi);
        garden.addPlant(aloeVera);

        int day;
        int availableSunlight;

        cout << "ROOFTOP GARDEN PLANT CARE SCHEDULER\n";
        cout << "Enter day number (starting from 1): ";
        cin >> day;

        if (cin.fail() || day <= 0) {
            throw invalid_argument("Day number must be a positive integer.");
        }

        cout << "Enter available sunlight hours (0-12): ";
        cin >> availableSunlight;

        if (cin.fail() || availableSunlight < 0 || availableSunlight > 12) {
            throw invalid_argument("Available sunlight must be between 0 and 12.");
        }

        CareScheduler scheduler;
        scheduler.showDailyCare(garden, day);
        scheduler.checkSunlightPlacement(garden, availableSunlight);
    }
    catch (const exception& e) {
        cout << "\nError: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
