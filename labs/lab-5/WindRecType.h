// WindRecType.h - Wind record data structure
// author Dhruv

#ifndef WINDRECTYPE_H
#define WINDRECTYPE_H

#include "Date.h"
#include "Time.h"
#include "Vector.h"

    /**
     * @brief Stores a single wind speed record with date and time
     */
typedef struct {
    Date d;
    Time t;
    float speed;
} WindRecType;

    /**
     * @brief A Vector of wind records
     */
typedef Vector<WindRecType> WindlogType;

#endif // WINDRECTYPE_H
