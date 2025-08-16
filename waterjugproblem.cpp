#include <iostream>
using namespace std;

int jugA, jugB;
int currA = 0, currB = 0;

// operations
void fillA() { currA = jugA; }
void fillB() { currB = jugB; }
void emptyA() { currA = 0; }
void emptyB() { currB = 0; }

void transferAtoB() {
    int canPour = min(currA, jugB - currB);
    currA -= canPour;
    currB += canPour;
}

void transferBtoA() {
    int canPour = min(currB, jugA - currA);
    currB -= canPour;
    currA += canPour;
}

bool checkGoal(int target) {
    return (currA == target || currB == target);
}

void simulate(int target) {
    currA = 0; currB = 0;
    while (!checkGoal(target)) {
        if (currB == 0) {
            fillB();   // pehle jug B bharo
        } else if (currA == jugA) {
            emptyA();  // agar jug A full hai to khali karo
        } else {
            transferBtoA(); // jug B se jug A me paani dalo
        }
        cout << "(" << currA << ", " << currB << ")\n";
    }
}

int main() {
    cout << "Enter capacity of Jug A: ";
    cin >> jugA;
    cout << "Enter capacity of Jug B: ";
    cin >> jugB;
    cout << "Enter target volume: ";
    int target;
    cin >> target;

    // GCD check
    int a = jugA, b = jugB;
    while (b != 0) {
        int t = b;
        b = a % b;
        a = t;
    }
    int gcdVal = a;

    if (target > max(jugA, jugB) || target % gcdVal != 0) {
        cout << "Target not possible with these jugs.\n";
        return 0;
    }

    cout << "Initial state: (0, 0)\n";
    simulate(target);

    cout << "Reached target = " << target << "\n";
    return 0;
}
