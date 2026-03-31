// Menu.h - Menu class interface for Assignment 2
//
// Encapsulates the interactive menu loop and all 5 menu options.
// Holds references to the shared data structures (map + BST).
// Follows MVC: Menu = View + Controller; DataLoader = data ingestion.
//
// author Dhruv Goswami
// student ID 35373785

#ifndef MENU_H
#define MENU_H

#include <map>
#include "Vector.h"
#include "WeatherRec.h"
#include "BST.h"

    /**
     * @class Menu
     * @brief Runs the interactive weather data query menu.
     *
     * Provides 5 options:
     *   1. Average wind speed and stdev for a given month and year
     *   2. Average temperature and stdev for each month of a given year
     *   3. Sample Pearson Correlation Coefficient (sPCC) for wind/temp/solar
     *      for a given month across all available years
     *   4. Write avg wind speed (stdev, MAD), avg temperature (stdev, MAD),
     *      and total solar radiation per month to WindTempSolar.csv
     *   5. Exit
     *
     * BST is used:
     *  - Options 1, 2, 4: BST.Search(year) to verify year has data
     *  - Option 3: BST.InOrder(YearCollector::Add) to collect sorted years
     *
     * @author Dhruv Goswami
     * @version 01
     * @date 28/03/2026
     */
class Menu
{
public:

        /**
         * @brief Constructor
         *
         * Stores references to the loaded data structures.
         *
         * @param data - map from year to Vector of WeatherRec records
         * @param yearTree - BST of unique years in the data
         */
    Menu(const std::map<int, Vector<WeatherRec>>& data, const BST<int>& yearTree);

        /**
         * @brief Runs the menu loop until the user selects Exit
         */
    void Run();

private:

    const std::map<int, Vector<WeatherRec>>& m_data;
    const BST<int>& m_yearTree;

        /**
         * @brief Option 1: Average wind speed and stdev for a specific month and year
         *
         * Converts m/s to km/h. Uses BST.Search to verify year exists.
         */
    void Option1() const;

        /**
         * @brief Option 2: Average temperature and stdev for each month of a year
         *
         * Uses BST.Search to verify year exists.
         */
    void Option2() const;

        /**
         * @brief Option 3: sPCC between wind/temp, wind/solar, temp/solar for a month
         *
         * Uses BST.InOrder traversal with function pointer callback to collect
         * sorted years. For each year, collects data for the given month.
         */
    void Option3() const;

        /**
         * @brief Option 4: Write avg wind, avg temp, total solar to WindTempSolar.csv
         *
         * Uses BST.Search to verify year exists. Includes stdev and MAD.
         */
    void Option4() const;
};

#endif // MENU_H
