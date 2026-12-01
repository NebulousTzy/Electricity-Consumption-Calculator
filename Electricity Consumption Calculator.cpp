#include <iostream>
using namespace std;

const int MONTHS = 6;
const double RATE = 12.50;

void inputConsumption(double* ptr) {
	for (int i = 0; i < MONTHS; i++) {
		while (true) {
			try {
				cout << "Enter consumption for Month " << i + 1 << " (kWh): ";
				double val;
				cin >> val;

				if (cin.fail()) {
					throw "Invalid input! Please enter a numeric value.";
				}
				if (val < 0) {
					throw "Consumption cannot be negative!";
				}
				if (val > 2000) {
					throw "Consumption cannot exceed 2,000 kWh per month!";
				}

				*(ptr + i) = val;
				break;
			}
			catch (const char* msg) {
				cout << "Error: " << msg << "\n";
				cin.clear();
				cin.ignore(1000, '\n');
			}
		}
	}
}
double calculateTotal(double* ptr) {
	double total = 0;
	for (int i = 0; i < MONTHS; i++) {
		total += *(ptr + i);
	}
	return total;
}
double calculateAverage(double* ptr) {
	return calculateTotal(ptr) / MONTHS;
}

int findPeakMonth(double* ptr) {
	int peakIndex = 0;
	for (int i = 1; i < MONTHS; i++) {
		if (*(ptr + i) > *(ptr + peakIndex)) {
			peakIndex = i;
		}
	}
	return peakIndex + 1;
}

double calculateBill(double totalConsumption) {
	return totalConsumption * RATE;
}

void displayReport(double* ptr) {
	double total = calculateTotal(ptr);
	double average = calculateAverage(ptr);
	int peakMonth = findPeakMonth(ptr);
	double bill = calculateBill(total);

	cout << "\n--- ELECTRICITY CONSUMPTION REPORT ---\n";
	for (int i = 0; i < MONTHS; i++) {
		cout << "Month " << i + 1 << ": " << *(ptr + i) << " kWh\n";
	}
	cout << "----------------------------------------\n";
	cout << "Total Consumption   : " << total << "kWh\n";
	cout << "Average Consumption : " << average << "kWh\n";
	cout << "Peak Usage Month    : Month " << peakMonth << "\n";
	cout << "Estimated Total Bill: P" << bill << "\n";
}

int main() {
	double consumption[MONTHS];

	inputConsumption(consumption);
	displayReport(consumption);

	return 0;
}