#include <cassert>
#include <format>
#include <iostream>

#include "Soonercam.hpp"
#include "ExposureSequence.hpp"
#include "CameraDevice.hpp"
#include "TimingDevice.hpp"

/**
 * @defgroup Test data macros.
 * @brief A set of macros used as data for the ExposureSequence tests.
 * @{
 */
#define	EXPSEQSTART	"2027-01-01 00:00:00"	/**< Exposure sequence start time. */
#define EXPTIME		0.5			/**< Exposure time. */
#define CADENCE		1.0			/**< Image cadence. */
#define NUMFRAME	3			/**< The number of frames in the sequence. */
/** @} */	// End test data macros


using namespace std;

void test_openCloseDevices() {
	
	ExposureSequence es(EXPSEQSTART, EXPTIME, CADENCE, NUMFRAME);
	
	assert(es.openDevices() == SCAM_SUCCESS);
	assert(es.closeDevices() == SCAM_SUCCESS);
}


int main() {

	test_openCloseDevices();
	cout << "Open/Close Devices test passed.\n";

	cout<< "All tests passed.\n";

	return 0;
}
