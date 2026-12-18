#include <cassert>
#include <cstdint>
#include <iostream>

#include "Soonercam.hpp"
#include "TimingDevice.hpp"

/**
 * @defgroup Test data macros.
 * @brief These macros are used to run the TimingDevice tests.
 * @{
 */
#define	UCVAL		0xff			/**< 0xff disables time matching. */
#define USVAL		0xffff			/**< 0xffff disables time matching. */
#define ULVAL		0x0000000001000000	/**< Set to 1 second in bit-coded decimal. */
/** @} */	// End Test data macros


using namespace std;

/**
 * @brief Test the TimingDevice class open an close functions.
 * @detail All should return SCAM_SUCCESS. Also tests if the
 * appropriate value of TimingState enum has been set during
 * each function call.
 */

void test_TimingDevice__devOpenClose() {
	
	TimingDevice 		td;
	
	assert(td.openTimingDevice() == SCAM_SUCCESS);
	assert(td.timingState == TimingDevice::TimingState::OPEN);
	assert(td.closeTimingDevice() == SCAM_SUCCESS);
	assert(td.timingState == TimingDevice::TimingState::CLOSED);
}


/**
 * @brief Test the TimingDevice class with the timer closed.
 * @detail All should return SCAM_FAIL.
 */
void test_TimingDevice__devClosed() {
	
	TimingDevice 		td;
	TIMEDEV_MATCH_STATUS 	tmstat;
	uint16_t		usval;
	
	assert(td.closeTimingDevice() == SCAM_FAIL);
	assert(td.getMatchReg(usval) == SCAM_FAIL);
	assert(td.setMatchReg(USVAL) == SCAM_FAIL);
	assert(td.setDpRam_Msec100_Msec10(UCVAL) == SCAM_FAIL);
	assert(td.setDpRam_SS(UCVAL) == SCAM_FAIL);
	assert(td.setDpRam_MM(UCVAL) == SCAM_FAIL);
	assert(td.setDpRam_HH(UCVAL) == SCAM_FAIL);
	assert(td.setDpRam_D1D0(UCVAL) == SCAM_FAIL);
	assert(td.setDpRam_XD2(UCVAL) == SCAM_FAIL);
	assert(td.setMatchExt() == SCAM_FAIL);
	assert(td.clearMatchExt() == SCAM_FAIL);
	assert(td.resetMatch() == SCAM_FAIL);
	assert(td.pollForMatch(ULVAL, tmstat) == SCAM_FAIL);
	assert(td.closeTimingDevice() == SCAM_FAIL);
}


/**
 * @brief Test the TimerDevice class methods with the timer card open.
 * @detail All calls should return SCAM_SUCCESS.
 */
void test_TimingDevice__devOpen() {
	
	TimingDevice 		td;
	TIMEDEV_MATCH_STATUS 	tmstat;
	uint16_t		usval;
	
	assert(td.openTimingDevice() == SCAM_SUCCESS);
	assert(td.getMatchReg(usval) == SCAM_SUCCESS);
	assert(td.setMatchReg(USVAL) == SCAM_SUCCESS);
	assert(td.setDpRam_Msec100_Msec10(UCVAL) == SCAM_SUCCESS);
	assert(td.setDpRam_SS(UCVAL) == SCAM_SUCCESS);
	assert(td.setDpRam_MM(UCVAL) == SCAM_SUCCESS);
	assert(td.setDpRam_HH(UCVAL) == SCAM_SUCCESS);
	assert(td.setDpRam_D1D0(UCVAL) == SCAM_SUCCESS);
	assert(td.setDpRam_XD2(UCVAL) == SCAM_SUCCESS);
	assert(td.setMatchExt() == SCAM_SUCCESS);
	assert(td.clearMatchExt() == SCAM_SUCCESS);
	assert(td.resetMatch() == SCAM_SUCCESS);
	assert(td.pollForMatch(ULVAL, tmstat) == SCAM_SUCCESS);
	assert(td.closeTimingDevice() == SCAM_SUCCESS);
}

/**
 * @brief The main test function.
 */
int main() {
	/* Needed because libJxi2 uses the wide char buffer. */
	ios_base::sync_with_stdio(false);

	test_TimingDevice__devOpenClose();
	cout << "Device open/close test passed.\n";

	test_TimingDevice__devClosed();
	cout << "Method tests with device closed passed.\n";

	test_TimingDevice__devOpen();
	cout << "Method tests with device open passed.\n";

	cout << "All tests passed.\n";

	return 0;
}
