#pragma once

// weather forecast
extern void BH_init();

// update BH status, returns true if update succeeded
extern bool BHupdateToday();

// is today a BH (public holiday)?
extern bool BHtoday();
