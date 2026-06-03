/********************************************************
 * time -- structure for storing time and date		*
 *							*
 * Programming problem: 12-2				*
 ********************************************************/
struct time_date {
    int year;			// Year
    unsigned short int month;	// Month (1-12)
    unsigned short int day;	// Day (1-31)

    unsigned short int hour;	// Hour (0-23)
    unsigned short int minute;	// Minute (0-59)
    unsigned short int second;	// Second (0-59)
};
