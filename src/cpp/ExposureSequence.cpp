#include <string>

#include "ExposureSequence.hpp"
#include "CameraDevice.hpp"
#include "TimingDevice.hpp"


using namespace std;


ExposureSequence::ExposureSequence(
		std::string expSeqStart,
		float expTime,
		float cadence,
		unsigned int numFrames
		) : cameraDevice(tpVecUtcP.get(), expTime, cadence, numFrames) {

	this->expSeqStart = expSeqStart;
	this->expTime = expTime;
	this->cadence = cadence;
	this->numFrames = numFrames;
}


ExposureSequence::~ExposureSequence() {
	;
}


SCAM_ERR ExposureSequence::openDevices() {
	
	if (this->cameraDevice.openCamera() != SCAM_SUCCESS) {
		return SCAM_FAIL;
	}
	if (this->timingDevice.openTimingDevice() != SCAM_SUCCESS) {
		return SCAM_FAIL;
	}
	return SCAM_SUCCESS;
}


SCAM_ERR ExposureSequence::closeDevices() {
	
	if (this->cameraDevice.closeCamera() != SCAM_SUCCESS) {
		return SCAM_FAIL;
	}
	if (this->timingDevice.closeTimingDevice() != SCAM_SUCCESS) {
		return SCAM_FAIL;
	}
	return SCAM_SUCCESS;
}
