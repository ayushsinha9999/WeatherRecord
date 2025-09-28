#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <stdexcept>
#include <chrono>

struct WeatherRecord {
    std::string date;
    std::string city;
    double temperature;
    int year;
};

class WeatherDataSystem {
private:
    std::vector<std::vector<double>> tempData;
    std::map<std::string, int> cityToIndex;
    std::map<int, int> yearToIndex;
    std::vector<std::string> indexToCity;
    std::vector<int> indexToYear;
    const double SENTINEL_VALUE = -999.0;
    int numYears;
    int numCities;

public:
    WeatherDataSystem(const std::vector<int>& years, const std::vector<std::string>& cities) {
        numYears = years.size();
        numCities = cities.size();

        indexToYear = years;
        indexToCity = cities;

        for (int i = 0; i < numYears; ++i) {
            yearToIndex[years[i]] = i;
        }
        for (int i = 0; i < numCities; ++i) {
            cityToIndex[cities[i]] = i;
        }
        
        populateArray();
    }

    void populateArray() {
        tempData.assign(numYears, std::vector<double>(numCities, SENTINEL_VALUE));
    }

    void insert(const WeatherRecord& data) {
        try {
            int yearIdx = yearToIndex.at(data.year);
            int cityIdx = cityToIndex.at(data.city);
            tempData[yearIdx][cityIdx] = data.temperature;
        } catch (const std::out_of_range& e) {
            std::cerr << "Error: Invalid year or city for record: " << data.city << ", " << data.year << std::endl;
        }
    }

    void deleteRecord(const std::string& city, int year) {
        try {
            int yearIdx = yearToIndex.at(year);
            int cityIdx = cityToIndex.at(city);
            tempData[yearIdx][cityIdx] = SENTINEL_VALUE;
            std::cout << "Record for " << city << " in " << year << " deleted." << std::endl;
        } catch (const std::out_of_range& e) {
            std::cerr << "Error: Could not delete. Invalid year or city." << std::endl;
        }
    }

    void retrieve(const std::string& city, int year) {
        try {
            int yearIdx = yearToIndex.at(year);
            int cityIdx = cityToIndex.at(city);
            double temp = tempData[yearIdx][cityIdx];
            if (temp == SENTINEL_VALUE) {
                std::cout << "No temperature data available for " << city << " in " << year << "." << std::endl;
            } else {
                std::cout << "Temperature for " << city << " in " << year << ": " << temp << " C" << std::endl;
            }
        } catch (const std::out_of_range& e) {
            std::cerr << "Error: Invalid year or city provided for retrieval." << std::endl;
        }
    }
    
    void rowMajorAccess(int year, const std::string& city) {
        try {
            int yearIdx = yearToIndex.at(year);
            int cityIdx = cityToIndex.at(city);
            int offset = yearIdx * numCities + cityIdx;
            
            std::cout << "Row-Major Access for " << city << " (" << year << "):" << std::endl;
            std::cout << "  - Indices: [Row=" << yearIdx << ", Col=" << cityIdx << "]" << std::endl;
            std::cout << "  - Offset Calculation: (row * numCities + col) = (" << yearIdx << " * " << numCities << " + " << cityIdx << ") = " << offset << std::endl;
            std::cout << "  - Value: " << *(&tempData[0][0] + offset) << " C" << std::endl;
        } catch (const std::out_of_range& e) {
            std::cerr << "Error: Invalid year or city." << std::endl;
        }
    }

    void columnMajorAccess(int year, const std::string& city) {
        try {
            int yearIdx = yearToIndex.at(year);
            int cityIdx = cityToIndex.at(city);
            int offset = cityIdx * numYears + yearIdx;
            
            std::cout << "Column-Major Access Simulation for " << city << " (" << year << "):" << std::endl;
            std::cout << "  - Indices: [Row=" << yearIdx << ", Col=" << cityIdx << "]" << std::endl;
            std::cout << "  - Offset Calculation: (col * numYears + row) = (" << cityIdx << " * " << numYears << " + " << yearIdx << ") = " << offset << std::endl;
            std::cout << "  - Value (accessed via standard C++ indexing): " << tempData[yearIdx][cityIdx] << " C" << std::endl;

        } catch (const std::out_of_range& e) {
            std::cerr << "Error: Invalid year or city." << std::endl;
        }
    }

    void compareAccessEfficiency() {
        volatile double temp_sum = 0.0;

        auto start_row = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < numYears; ++i) {
            for (int j = 0; j < numCities; ++j) {
                temp_sum += tempData[i][j];
            }
        }
        auto end_row = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::micro> row_duration = end_row - start_row;

        temp_sum = 0.0; 
        auto start_col = std::chrono::high_resolution_clock::now();
        for (int j = 0; j < numCities; ++j) {
            for (int i = 0; i < numYears; ++i) {
                temp_sum += tempData[i][j];
            }
        }
        auto end_col = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::micro> col_duration = end_col - start_col;

        std::cout << "\n--- Access Method Efficiency Comparison ---" << std::endl;
        std::cout << "Time taken for full traversal (Row-Major): " << row_duration.count() << " microseconds." << std::endl;
        std::cout << "Time taken for full traversal (Column-Major): " << col_duration.count() << " microseconds." << std::endl;
        std::cout << "Note: Row-major is typically faster in C++ due to memory layout and CPU caching." << std::endl;
    }


    void displayData() {
        std::cout << "\n--- Weather Data Storage System ---" << std::endl;
        std::cout << std::left << std::setw(10) << "Year";
        for (const auto& city : indexToCity) {
            std::cout << std::setw(12) << city;
        }
        std::cout << std::endl;
        std::cout << std::string(10 + 12 * numCities, '-') << std::endl;

        for (int i = 0; i < numYears; ++i) {
            std::cout << std::left << std::setw(10) << indexToYear[i];
            for (int j = 0; j < numCities; ++j) {
                if (tempData[i][j] == SENTINEL_VALUE) {
                    std::cout << std::setw(12) << "N/A";
                } else {
                    std::cout << std::fixed << std::setprecision(1) << std::setw(12) << tempData[i][j];
                }
            }
            std::cout << std::endl;
        }
    }

    void analyzeComplexity() {
        std::cout << "\n--- Time and Space Complexity Analysis ---" << std::endl;
        std::cout << "Let Y be the number of years and C be the number of cities." << std::endl;
        std::cout << "Space Complexity: O(Y * C)" << std::endl;
        std::cout << "  - The storage is dominated by the 2D array of size Y x C." << std::endl;
        std::cout << "Time Complexity:" << std::endl;
        std::cout << "  - Insert: O(1) for array access. (After map lookups which are O(log Y) and O(log C))" << std::endl;
        std::cout << "  - Delete: O(1) for array access. (After map lookups)" << std::endl;
        std::cout << "  - Retrieve: O(1) for array access. (After map lookups)" << std::endl;
        std::cout << "------------------------------------------" << std::endl;
    }
};

int main() {
    std::vector<int> years = {2023, 2024, 2025};
    std::vector<std::string> cities = {"Delhi", "Mumbai", "Kolkata", "Chennai"};

    WeatherDataSystem wds(years, cities);

    wds.insert({ "15-06-2024", "Delhi", 41.5, 2024 });
    wds.insert({ "15-06-2024", "Mumbai", 32.0, 2024 });
    wds.insert({ "01-01-2025", "Kolkata", 22.5, 2025 });
    wds.insert({ "20-09-2023", "Chennai", 35.1, 2023 });
    wds.insert({ "20-09-2023", "Delhi", 38.2, 2023 });

    wds.displayData();

    std::cout << "\n--- Retrieving Data ---" << std::endl;
    wds.retrieve("Delhi", 2024);
    wds.retrieve("Kolkata", 2023);

    std::cout << "\n--- Deleting Data ---" << std::endl;
    wds.deleteRecord("Delhi", 2024);
    wds.displayData();

    std::cout << "\n--- Demonstrating Access Methods ---" << std::endl;
    wds.rowMajorAccess(2023, "Chennai");
    wds.columnMajorAccess(2023, "Chennai");

    wds.compareAccessEfficiency();
    
    wds.analyzeComplexity();

    return 0;
}