#if ORTUR_BOARD >= 60
#include "User_Setup_OrturV6x.h"
#elif ORTUR_BOARD >= 50
#include "User_Setup_OrturV5x.h"
#else
#error "Please select a user setups."
#endif
