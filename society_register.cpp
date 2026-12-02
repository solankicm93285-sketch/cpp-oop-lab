
#include <iostream>
#include <string>
#include <iomanip>

// ---------------------------------------------------------------
// Task 1: class Flat (all members public for now)
// ---------------------------------------------------------------
class Flat {
public:
    int flat_no;
    std::string owner;
    double due;

    void show();                 // prints one flat on one line
    void pay_due(double amount); // Task 2
    void add_fine(double amount);// Task 2
};                               // class definition ends with a semicolon

void Flat::show() {
    std::cout << "Flat " << flat_no
              << " | Owner: " << owner
              << " | Due: " << std::fixed << std::setprecision(2) << due
              << "\n";
}

// ---------------------------------------------------------------
// Task 2: member functions defined outside the class
// ---------------------------------------------------------------
void Flat::pay_due(double amount) {
    if (amount <= 0) {
        std::cout << "Amount must be positive.\n";
        return;
    }
    due -= amount;
    if (due < 0) {   // due never falls below 0
        due = 0;
    }
}

void Flat::add_fine(double amount) {
    if (amount <= 0) {
        std::cout << "Fine must be positive.\n";
        return;
    }
    due += amount;
}

int main() {
    // -----------------------------------------------------------
    // Task 1: one Flat object, set members, call show()
    // -----------------------------------------------------------
    std::cout << "=== Task 1: single flat ===\n";
    Flat f;
    f.flat_no = 101;
    f.owner = "Asha Mehta";
    f.due = 1200;
    f.show();

    // -----------------------------------------------------------
    // Task 2: test pay_due and add_fine on one flat (due = 1200)
    // -----------------------------------------------------------
    std::cout << "\n=== Task 2: pay_due / add_fine test ===\n";
    Flat t;
    t.flat_no = 102;
    t.owner = "Ravi Shah";
    t.due = 1200;
    t.show();

    t.pay_due(500);     // expected due 700
    std::cout << "After paying 500:  ";
    t.show();

    t.pay_due(5000);    // expected due 0
    std::cout << "After paying 5000: ";
    t.show();

    t.add_fine(200);    // expected due 200
    std::cout << "After fine 200:    ";
    t.show();

    // -----------------------------------------------------------
    // Task 3: array of five Flat objects, filled with a for loop
    // -----------------------------------------------------------
    std::cout << "\n=== Task 3: register of five flats ===\n";
    Flat flats[5];
    std::string owners[5] = {"Meera Patel", "Kabir Joshi", "Nisha Desai",
                             "Arjun Trivedi", "Pooja Nair"};
    double dues[5] = {1500, 2200, 500, 3000, 1800};

    for (int i = 0; i < 5; i++) {
        flats[i].flat_no = 201 + i;   // 201..205
        flats[i].owner = owners[i];
        flats[i].due = dues[i];
    }

    double total = 0;
    for (int i = 0; i < 5; i++) {
        flats[i].show();
        total += flats[i].due;
    }
    std::cout << "Total outstanding due: " << std::fixed
              << std::setprecision(2) << total << "\n";

    // -----------------------------------------------------------
    // Task 4: menu loop - dues changed ONLY via member functions
    // -----------------------------------------------------------
    std::cout << "\n=== Task 4: menu ===\n";
    while (true) {
        int no;
        std::cout << "\nEnter flat number (201-205, 0 to quit): ";
        if (!(std::cin >> no)) break;       // stop on bad/EOF input
        if (no == 0) break;

        int idx = -1;
        for (int i = 0; i < 5; i++) {
            if (flats[i].flat_no == no) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            std::cout << "No such flat.\n";
            continue;
        }

        flats[idx].show();
        int choice;
        std::cout << "1) Pay due  2) Add fine  : ";
        std::cin >> choice;

        double amount;
        if (choice == 1) {
            std::cout << "Amount to pay: ";
            std::cin >> amount;
            double before = flats[idx].due;
            flats[idx].pay_due(amount);
            if (amount > before) {
                std::cout << "Paid more than due; due is now 0.\n";
            }
        } else if (choice == 2) {
            std::cout << "Fine amount: ";
            std::cin >> amount;
            flats[idx].add_fine(amount);
        } else {
            std::cout << "Invalid choice.\n";
            continue;
        }
        flats[idx].show();
    }

    std::cout << "\n=== Final register ===\n";
    total = 0;
    for (int i = 0; i < 5; i++) {
        flats[i].show();
        total += flats[i].due;
    }
    std::cout << "Total outstanding due: " << std::fixed
              << std::setprecision(2) << total << "\n";

    return 0;
}
