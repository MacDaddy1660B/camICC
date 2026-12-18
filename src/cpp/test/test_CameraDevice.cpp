#include <cassert>
#include <chrono>
#include <future>
#include <iostream>
#include <memory>
#include <thread>
#include <vector>

#include "Soonercam.hpp"
#include "CameraDevice.hpp"

/**
 * @defgroup CameraDevice class test data macros.
 * @brief These are data used to test the CameraDevice class.
 * @{
 */
#define	TRIGGERDELAY		0.0		/**< No delay between trigger and exposure start. */
#define EXPOSURETIME		0.0		/**< Exposure time, in seconds. */
#define PIXELTYPE		2.0		/**< 16-bit pixels e.g. DCAM_PIXELTYPE_MONO16. */
#define BINNING			1.0		/**< Pixel binning value e.g. DCAMPROP_BINNING__1 */
#define SUBARRAY_HPOS		0.0		/**< Location of horizontal subarray offset, in pixels. */
#define SUBARRAY_HSIZE		256.0		/**< Horizontal width of a subarray, in pixels. */
#define SUBARRAY_VPOS		0.0		/**< Location of vertical subarray offset, in pixels. */
#define SUBARRAY_VSIZE		256.0		/**< Vertical width of subarray, in pixels. */
#define NUMFRAME		3		/**< A reasonable number of frames to initialize. */
#define WAIT_TIMEOUT		5000		/**< A reasonable wait timeout, in milliseconds. */
#define BLOCK_BEFORE_ABORTWAIT	500us		/**< Time spent blocking main thread before calling abortWait */
#define CADENCE			1.0		/**< A fake image cadence. */
#define EXPSEQ_START_TIME	"2027-01-01 00:00:00" /** < A fake sequence start time */

/** @} */	// CameraDevice class test data macros.


using namespace std;
using tpointUtcUsec = chrono::utc_time<chrono::microseconds>;

/**
 * @brief This function initializes the vector of time
 * points to be used 
 */
void initVecTpoint ( vector<tpointUtcUsec>* vecTpoint) {
	
	tpointUtcUsec		tpoint;
	istringstream 		ss{EXPSEQ_START_TIME};

	ss >> chrono::parse("%Y-%m-%d %H:%M:%S", tpoint);

	if (!ss.fail()) {
		vecTpoint->at(0) = tpoint;
	} else {
		cout << "Parsing time string failed.\n";
	}
	cout << format("The timepoint list is: {} ", vecTpoint->at(0));
	for (size_t i=1; i < vecTpoint->size(); i++) {
		vecTpoint->at(i) = vecTpoint->at(i-1) + 
			chrono::duration_cast<chrono::seconds>(chrono::duration<float>(CADENCE));
		cout << format("{} ", vecTpoint->at(i));
	}
	cout << "\n";
}
 

/**
 * @brief Tests the CameraDevice class open and close functions.
 * @details openCamera and closeCamera should return SCAM_SUCCESS.
 * The value of the internal cameraState enum is also tested.
 */
void test_CameraDevice__devOpenClose() {

	auto		tpVecP=make_unique<vector<tpointUtcUsec>>(NUMFRAME);
	float 		expTime=EXPOSURETIME;
	float 		cadence=CADENCE;
	unsigned int 	numFrames = NUMFRAME;

	initVecTpoint(tpVecP.get());

	CameraDevice 	cd(tpVecP.get(), &expTime, &cadence, &numFrames);

	assert(cd.openCamera() == SCAM_SUCCESS);
	assert(cd.cameraState == CameraDevice::CameraState::OPEN);
	assert(cd.closeCamera() == SCAM_SUCCESS);
	assert(cd.cameraState == CameraDevice::CameraState::CLOSED);
}


/**
 * @brief Tests the CameraDevice public class member functions with the
 * camera closed.
 * @details Calls every function with valid input, but with the
 * camera closed. All functions should return SCAM_FAIL.
 */
void test_CameraDevice__devClosed() {
	
	auto		tpVecP=make_unique<vector<tpointUtcUsec>>(NUMFRAME);
	float 		expTime=EXPOSURETIME;
	float 		cadence=CADENCE;
	unsigned int 	numFrames = NUMFRAME;

	initVecTpoint(tpVecP.get());

	CameraDevice 	cd(tpVecP.get(), &expTime, &cadence, &numFrames);
	double		dv;
	bool 		bv;

	assert(cd.closeCamera() == SCAM_FAIL);
	assert(cd.setDcamProp_TriggerSource_External() == SCAM_FAIL);
	assert(cd.setDcamProp_TriggerActive_Edge() == SCAM_FAIL);
	assert(cd.setDcamProp_TriggerPolarity_Positive() == SCAM_FAIL);
	assert(cd.setDcamProp_TriggerDelay(TRIGGERDELAY) == SCAM_FAIL);
	assert(cd.setDcamProp_ExposureTime(EXPOSURETIME) == SCAM_FAIL);
	assert(cd.setDcamProp_PixelType(PIXELTYPE) == SCAM_FAIL);
	assert(cd.setDcamProp_Binning(BINNING) == SCAM_FAIL);
	assert(cd.setDcamProp_SubarrayMode_On() == SCAM_FAIL);
	assert(cd.setDcamProp_SubarrayMode_Off() == SCAM_FAIL);
	assert(cd.setDcamProp_SubarrayHPos(SUBARRAY_HPOS) == SCAM_FAIL);
	assert(cd.setDcamProp_SubarrayHSize(SUBARRAY_HSIZE) == SCAM_FAIL);
	assert(cd.setDcamProp_SubarrayVPos(SUBARRAY_VPOS) == SCAM_FAIL);
	assert(cd.setDcamProp_SubarrayVSize(SUBARRAY_VSIZE) == SCAM_FAIL);
	assert(cd.getDcamProp_TriggerDelay(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_ExposureTime(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_ImageWidth(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_ImageHeight(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_RowBytes(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_PixelType(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_Binning(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_SubarrayMode(bv) == SCAM_FAIL);
	assert(cd.getDcamProp_SubarrayHPos(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_SubarrayHSize(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_SubarrayVPos(dv) == SCAM_FAIL);
	assert(cd.getDcamProp_SubarrayVSize(dv) == SCAM_FAIL);
	assert(cd.openWait() == SCAM_FAIL);
	assert(cd.closeWait() == SCAM_FAIL);
	assert(cd.initBuffer(NUMFRAME) == SCAM_FAIL);
	assert(cd.closeBuffer() == SCAM_FAIL);
	assert(cd.startCaptureSeq() == SCAM_FAIL);
	assert(cd.stopCaptureSeq() == SCAM_FAIL);
	assert(cd.startWait(WAIT_TIMEOUT) == SCAM_FAIL);
	assert(cd.abortWait() == SCAM_FAIL);
	assert(cd.readBufToFits() == SCAM_FAIL);
}


/**
 * @brief Test the CameraDevice public class member functions with the
 * camera open.
 * @details Calls all functions that can be called with no active
 * image capture sequence in progress. Checks values for setter/getter
 * pairs. All functions should return SCAM_SUCCESS.
 */
void test_CameraDevice__devOpen() {
	
	auto 		tpVecP=make_unique<vector<tpointUtcUsec>>(NUMFRAME);
	float 		expTime=EXPOSURETIME;
	float 		cadence=CADENCE;
	unsigned int 	numFrames = NUMFRAME;

	initVecTpoint(tpVecP.get());

	CameraDevice 	cd(tpVecP.get(), &expTime, &cadence, &numFrames);
	double		dv;
	bool 		bv;

	assert(cd.openCamera() == SCAM_SUCCESS);
	assert(cd.setDcamProp_TriggerSource_External() == SCAM_SUCCESS);
	assert(cd.setDcamProp_TriggerActive_Edge() == SCAM_SUCCESS);
	assert(cd.setDcamProp_TriggerPolarity_Positive() == SCAM_SUCCESS);

	/* Set/get TRIGGERDELAY */	
	assert(cd.setDcamProp_TriggerDelay(TRIGGERDELAY) == SCAM_SUCCESS);
	assert(cd.getDcamProp_TriggerDelay(dv) == SCAM_SUCCESS);
	assert(dv == TRIGGERDELAY && "DCAM prop Trigger delay should == TRIGGERDELAY");
	
	/* Set/get EXPOSURETIME */	
	assert(cd.setDcamProp_ExposureTime(EXPOSURETIME) == SCAM_SUCCESS);
	assert(cd.getDcamProp_ExposureTime(dv) == SCAM_SUCCESS);
	
	/* Set/get PIXELTYPE */	
	assert(cd.setDcamProp_PixelType(PIXELTYPE) == SCAM_SUCCESS);
	assert(cd.getDcamProp_PixelType(dv) == SCAM_SUCCESS);
	assert(dv == PIXELTYPE && "DCAM prop Pixel type should == PIXELTYPE");

	/* Set/get SUBARRAYMODE ON */	
	assert(cd.setDcamProp_SubarrayMode_On() == SCAM_SUCCESS);
	assert(cd.getDcamProp_SubarrayMode(bv) == SCAM_SUCCESS);
	assert(bv == true && "DCAM prop SUBARRAY_MODE should == DCAMPROP_MODE__ON");
	
	/* Set/get SUBARRAYHPOS */	
	assert(cd.setDcamProp_SubarrayHPos(SUBARRAY_HPOS) == SCAM_SUCCESS);
	assert(cd.getDcamProp_SubarrayHPos(dv) == SCAM_SUCCESS);
	assert(dv == SUBARRAY_HPOS && "DCAM prop SUBARRAY_HPOS should == SUBARRAY_HPOS");

	/* Set/get SUBARRAYHSIZE */	
	assert(cd.setDcamProp_SubarrayHSize(SUBARRAY_HSIZE) == SCAM_SUCCESS);
	assert(cd.getDcamProp_SubarrayHSize(dv) == SCAM_SUCCESS);
	assert(dv == SUBARRAY_HSIZE && "DCAM prop SUBARRAY_HSIZE should == SUBARRAY_HSIZE");
	
	/* Set/get SUBARRAYVPOS */	
	assert(cd.setDcamProp_SubarrayVPos(SUBARRAY_VPOS) == SCAM_SUCCESS);
	assert(cd.getDcamProp_SubarrayVPos(dv) == SCAM_SUCCESS);
	assert(dv == SUBARRAY_VPOS && "DCAM prop SUBARAAY_VPOS should == SUBARRAY_VPOS");
	
	/* Set/get SUBARRAYVSIZE */	
	assert(cd.setDcamProp_SubarrayVSize(SUBARRAY_VSIZE) == SCAM_SUCCESS);
	assert(cd.getDcamProp_SubarrayVSize(dv) == SCAM_SUCCESS);
	assert(dv == SUBARRAY_VSIZE && "DCAM prop SUBARRAY_VSIZE should == SUBARRAY_VSIZE");
	
	/* Set/get SUBARRAYMODE OFF */	
	assert(cd.setDcamProp_SubarrayMode_Off() == SCAM_SUCCESS);
	assert(cd.getDcamProp_SubarrayMode(bv) == SCAM_SUCCESS);
	assert(bv == false && "DCAM prop SUBARRAY_MODE should == DCAMPROP_MODE__OFF");
	
	assert(cd.getDcamProp_ImageWidth(dv) == SCAM_SUCCESS);
	assert(cd.getDcamProp_ImageHeight(dv) == SCAM_SUCCESS);
	assert(cd.getDcamProp_RowBytes(dv) == SCAM_SUCCESS);
	assert(cd.openWait() == SCAM_SUCCESS);
	assert(cd.closeWait() == SCAM_SUCCESS);
	assert(cd.initBuffer(NUMFRAME) == SCAM_SUCCESS);
	assert(cd.closeBuffer() == SCAM_SUCCESS);
	assert(cd.closeCamera() == SCAM_SUCCESS);
}


/**
 * @brief Test the CameraDevice class member functions related to
 * startWait and abortWait.
 * @details Test the waitStart and abortWait member function by
 * starting a wait event and then aborting it. startWait is
 * called asynchronously on a worker thread. The main thread blocks
 * for a short time to allow startWait to enter its wait state. Then 
 * abortWait is called, and it should return SCAM_SUCCESS.
 * The result from the worker thread is awaited, and it should 
 * be SCAM_FAIL. If the SCAM_DEBUG flag is set high in Soonercam.hpp,
 * it is normal to see the following message printed to
 * standard output:
 * FAILED: (DCAMERR)0x80000102 Process Aborted! @ dcamwait_start()
 */
void test_CameraDevice__devStartWaitAbortWait() {

	auto 		tpVecP=make_unique<vector<tpointUtcUsec>>(NUMFRAME);
	float 		expTime=EXPOSURETIME;
	float 		cadence=CADENCE;
	unsigned int 	numFrames = NUMFRAME;

	initVecTpoint(tpVecP.get());

	CameraDevice 	cd(tpVecP.get(), &expTime, &cadence, &numFrames);

	assert(cd.openCamera() == SCAM_SUCCESS);
	//assert(cd.initBuffer(NUMFRAME) == SCAM_SUCCESS);
	assert(cd.openWait() == SCAM_SUCCESS);
	
	future<SCAM_ERR> waitFuture = async(
			launch::async,
			&CameraDevice::startWait,
			&cd,
			WAIT_TIMEOUT
			);
	this_thread::sleep_for(BLOCK_BEFORE_ABORTWAIT);
	assert((&cd)->abortWait() == SCAM_SUCCESS);
	waitFuture.wait();
	assert(waitFuture.get() == SCAM_FAIL);

	assert(cd.closeWait() == SCAM_SUCCESS);
	//assert(cd.closeBuffer() == SCAM_SUCCESS);
	assert(cd.closeCamera() == SCAM_SUCCESS);
	;
}


/**
 * @brief Test the CameraDevice class member functions with the
 * camera open, and start an image capture sequence.
 * @details Test all member functions that require an active image
 * capture sequence running in the background.
 */
void test_CameraDevice__devOpenCaptureSequence() {

	auto 		tpVecP=make_unique<vector<tpointUtcUsec>>(NUMFRAME);
	float 		expTime=EXPOSURETIME;
	float 		cadence=CADENCE;
	unsigned int 	numFrames = NUMFRAME;

	initVecTpoint(tpVecP.get());

	CameraDevice 	cd(tpVecP.get(), &expTime, &cadence, &numFrames);

	assert(cd.openCamera() == SCAM_SUCCESS);
	assert(cd.setDcamProp_TriggerSource_Internal() == SCAM_SUCCESS);
	assert(cd.setDcamProp_ExposureTime(EXPOSURETIME) == SCAM_SUCCESS);
	assert(cd.initBuffer(NUMFRAME) == SCAM_SUCCESS);
	assert(cd.openWait() == SCAM_SUCCESS);
	assert(cd.startCaptureSeq() == SCAM_SUCCESS);
	assert(cd.startWait(WAIT_TIMEOUT) == SCAM_SUCCESS);
	assert(cd.stopCaptureSeq() == SCAM_SUCCESS);
	assert(cd.closeWait() == SCAM_SUCCESS);
	assert(cd.readBufToFits() == SCAM_SUCCESS);
	assert(cd.closeBuffer() == SCAM_SUCCESS);
	assert(cd.closeCamera() == SCAM_SUCCESS);
	;
}


int main() {

	test_CameraDevice__devOpenClose();
	cout << "CameraDevice open/close test passed.\n";

	test_CameraDevice__devClosed();
	cout << "CameraDevice closed tests passed.\n";

	test_CameraDevice__devOpen();
	cout << "CameraDevice open tests passed.\n";

	test_CameraDevice__devStartWaitAbortWait();
	cout << "CameraDevice StartWait/AbortWait test passed.\n";

	test_CameraDevice__devOpenCaptureSequence();
	cout << "CameraDevice active capture sequence tests passed.\n";

	cout << "All tests passed.\n";

	return 0;
}
