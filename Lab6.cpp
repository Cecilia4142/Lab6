/*
 * Name: Cecilia Calice
 * Course: CST 113
 * Lab: Lab 6
 * Description: reads daily step counts
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

int main()
{
    const int MIN_GOAL = 1000;
    const int MAX_GOAL = 30000;
    const int MILESTONE = 100000;
    const int SENTINEL = -1;
    const int BAR_WIDTH = 20;

    int goal;
    int steps = 0;
    int days = 0;
    int total = 0;
    int bestSteps = 0;
    int bestDay = 0;
    int goalDays = 0;

    int milestoneTotal = 0;
    int milestoneDay = 0;
    bool found = false;

    int filled = 0;
    int count = 0;

    double average = 0;
    double percent = 0;

    string bar = "";

    cout << "Welcome to the Step Challenge Tracker!" << endl;

    do
    {
        cout << "Enter your daily step goal (1000 to 30000): ";
        cin >> goal;

        if (goal < MIN_GOAL || goal > MAX_GOAL)
        {
            cout << "That goal is out of range. Try again." << endl;
        }

    } while (goal < MIN_GOAL || goal > MAX_GOAL);

    ifstream inFile;
    inFile.open("steps.txt");

    if (!inFile)
    {
        cout << "Could not open steps.txt." << endl;
        return 1;
    }

    inFile >> steps;

    while (inFile)
    {
        days++;
        total = total + steps;

        if (days == 1 || steps > bestSteps)
        {
            bestSteps = steps;
            bestDay = days;
        }

        if (steps >= goal)
        {
            goalDays++;
        }

        inFile >> steps;
    }

    inFile.close();

    cout << endl;
    cout << "Read " << days << " days from steps.txt ("
         << total << " steps)." << endl;

    ifstream secondFile;
    secondFile.open("steps.txt");

    secondFile >> steps;

    while (secondFile && !found)
    {
        milestoneDay++;
        milestoneTotal = milestoneTotal + steps;

        if (milestoneTotal >= MILESTONE)
        {
            found = true;
        }
        else
        {
            secondFile >> steps;
        }
    }

    if (found)
    {
        cout << "You passed " << MILESTONE
             << " total steps on day "
             << milestoneDay << "." << endl;
    }
    else
    {
        cout << "The milestone was not reached." << endl;
    }

    secondFile.close();

    cout << endl;
    cout << "The file may be missing your most recent days." << endl;
    cout << "Enter the step count for each extra day (-1 to stop): ";
    cin >> steps;

    while (steps != SENTINEL)
    {
        days++;
        total = total + steps;

        if (days == 1 || steps > bestSteps)
        {
            bestSteps = steps;
            bestDay = days;
        }

        if (steps >= goal)
        {
            goalDays++;
        }

        cout << "Next day (-1 to stop): ";
        cin >> steps;
    }

    if (days > 0)
    {
        average = 1.0 * total / days;
        percent = 100.0 * goalDays / days;
        filled = goalDays * BAR_WIDTH / days;
    }

    while (count < BAR_WIDTH)
    {
        if (count < filled)
        {
            bar = bar + '#';
        }
        else
        {
            bar = bar + '-';
        }

        count++;
    }

    cout << endl;
    cout << "===== Step Challenge Report =====" << endl;
    cout << "Daily goal:      " << goal << endl;
    cout << "Days recorded:   " << days << endl;
    cout << "Total steps:     " << total << endl;

    cout << fixed << setprecision(1);

    cout << "Average per day: " << average << endl;
    cout << "Best day:        day " << bestDay
         << " (" << bestSteps << " steps)" << endl;
    cout << "Goal met:        " << goalDays
         << " of " << days << " days" << endl;
    cout << "Progress:        [" << bar << "] "
         << percent << "%" << endl;

    ofstream outFile;
    outFile.open("results.txt", ios::app);

    outFile << "===== Step Challenge Report =====" << endl;
    outFile << "Daily goal:      " << goal << endl;
    outFile << "Days recorded:   " << days << endl;
    outFile << "Total steps:     " << total << endl;

    outFile << fixed << setprecision(1);

    outFile << "Average per day: " << average << endl;
    outFile << "Best day:        day " << bestDay
            << " (" << bestSteps << " steps)" << endl;
    outFile << "Goal met:        " << goalDays
            << " of " << days << " days" << endl;
    outFile << "Progress:        [" << bar << "] "
            << percent << "%" << endl;

    outFile << endl;

    outFile.close();

    return 0;
}
