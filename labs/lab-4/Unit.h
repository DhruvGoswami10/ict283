#ifndef UNIT_H
#define UNIT_H

#include <iostream>
#include <string>

    /**
     * @class Unit
     * @brief Stores information about a university unit
     *
     * Holds unit ID, unit name, and number of credits.
     * Renamed from Course (Lab 2) to represent a Murdoch unit.
     *
     * @author Dhruv
     * @version 01
     * @date 10/02/2026
     */
class Unit {
public:

        /**
         * @brief Default constructor
         *
         * Initialises all members to default values.
         */
    Unit();

        /**
         * @brief Parameterised constructor
         *
         * @param unitId - the unit identifier
         * @param unitName - the full name of the unit
         * @param credits - number of credits for the unit
         */
    Unit(const std::string& unitId, const std::string& unitName, int credits);

        /**
         * @brief Gets the unit identifier
         * @return const std::string& - the unit ID
         */
    const std::string& GetUnitId() const;

        /**
         * @brief Gets the unit name
         * @return const std::string& - the full unit name
         */
    const std::string& GetUnitName() const;

        /**
         * @brief Gets the number of credits
         * @return int - number of credits
         */
    int GetCredits() const;

        /**
         * @brief Sets the unit identifier
         * @param unitId - the unit ID
         */
    void SetUnitId(const std::string& unitId);

        /**
         * @brief Sets the unit name
         * @param unitName - the full unit name
         */
    void SetUnitName(const std::string& unitName);

        /**
         * @brief Sets the number of credits
         * @param credits - number of credits
         */
    void SetCredits(int credits);

private:
    std::string unitId;
    std::string unitName;
    int credits;
};

    /**
     * @brief Outputs unit information to a stream
     *
     * Outputs unit ID, unit name, and credits.
     * Non-member, non-friend function using public getters only.
     *
     * @param os - the output stream
     * @param u - the unit to output
     * @return std::ostream& - the output stream
     */
std::ostream& operator<<(std::ostream& os, const Unit& u);

    /**
     * @brief Reads unit information from a stream
     *
     * Reads unit ID (one word), unit name (full line), credits.
     * Non-member, non-friend function using public setters only.
     *
     * @param input - the input stream
     * @param u - the unit to read into
     * @return std::istream& - the input stream
     */
std::istream& operator>>(std::istream& input, Unit& u);

#endif // UNIT_H
