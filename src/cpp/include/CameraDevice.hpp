/**
 * @file CameraDevice.hpp
 * @brief Declaration of the CameraDevice class.
 * @details More details.
 *
 * @author Gordon A. MacDonald, Ph.D
 * @date October 2026
 */

#ifndef CAMERADEVICE_H
#define CAMERADEVICE_H

#include <chrono>
#include <vector>

#include "Soonercam.hpp"

// DCAM API Hamamatsu headers
#include "console4.h"
#include "common.h"


/**
 * @brief A custom formatter for DCAMIDPROP enums.
 */
template<>
struct std::formatter<DCAMIDPROP> : formatter<int> {
	auto format(DCAMIDPROP idProp, auto& ctx) const {
		return formatter<int>::format(static_cast<int>(idProp), ctx);
	}
};


class CameraDevice {
	private:
		/**
		 * @brief A class variable which holds the error state of the DCAM API.
		 */
		DCAMERR			dcamErr;

		/**
		 * @brief A class variable that holds the handle to the target camera device.
		 */
		HDCAM			hdcam;

		/**
		 * @brief Specifies initialization options for the DCAM API and receives the
		 * number of connected devices. 
		 */
		DCAMAPI_INIT		apiInit;

		/**
		 * @brief Specifies the device index to be opened and receives the HDCAM
		 * handle of the device.
		 */
		DCAMDEV_OPEN		devOpen;

		/**
		 * @brief Specifies the HDCAM handle and acquires the HDCAMWAIT handle.
		 */
		DCAMWAIT_OPEN		waitOpen;

		/**
		 * @brief This contains a wait handle for wait events sent from the camera device.
		 */
		HDCAMWAIT		hwait;

		/**
		 * @brief Specifies the event the DCAM API will wait for.
		 */
		DCAMWAIT_START		waitStart;
		
		/**
		 * @brief Receives and specifies the current transfer status.
		 */
		DCAMCAP_TRANSFERINFO	capTransInfo;

		/**
		 * @brief Specifies image frame data and frame metadata.
		 */
		DCAMBUF_FRAME		bufferFrame;

		/**
		 * @brief Bridge the call to _getDcamProp to get a value associated with a DCAMIDPROP.
		 */
		SCAM_ERR _bridge_getDcamProp( DCAMIDPROP idProp, double &value);

		/**
		 * @brief Bridge the call to _setDcamPRop to set a value associated with a DCAMIDPROP.
		 */
		SCAM_ERR _bridge_setDcamProp( DCAMIDPROP idProp, double value);

		/**
		 * @brief Uses DCAM API to get a value associated with a DCAMIDPROP.
		 */
		DCAMERR _getDcamProp( DCAMIDPROP idProp, double &value);
		
		/**
		 * @brief Uses DCAM API to set a value associated with a DCAMIDPROP.
		 */
		DCAMERR _setDcamProp( DCAMIDPROP idProp, double value);
		
		/**
		 * @brief Uses DCAM API to get the frame count and index of the last
		 * frame.
		 */
		DCAMERR _captureTransferInfo();

		/**
		 * @brief A pointer to the parent class list of time points.
		 */
		std::vector<std::chrono::utc_time<std::chrono::microseconds>>*
					tpVec;
		
		/**
		 * @brief A pointer to the parent class exposure time.
		 */
		float			expTime;
		
		/**
		 * @brief A pointer to the parent class cadence.
		 */
		float			cadence;
		
		/**
		 * @brief A pointer to the parent class total requested frames.
		 */
		unsigned int		numFrames;

	public:
		/**
		 * @brief The class constructor.
		 * @param
		 * @return
		 * @detail
		 */
		CameraDevice(
				std::vector<std::chrono::time_point<std::chrono::utc_clock, std::chrono::microseconds>>*
				tpVec, 
				float expTime,
				float cadence,
				unsigned int numFrames
				);

		/**
		 * @brief The class destructor.
		 * @param
		 * @return
		 * @detail
		 */
		~CameraDevice();
		
		/**
		 * @brief Scoped enum used for keeping track of the
		 * state of the DCAM API and the camera.
		 */
		enum class CameraState {
			OPEN,	/** @brief DCAM API initialized and camera opened. */
			CLOSED,	/** @brief DCAM API uninitialized and camera not open */
			ERROR	/** @brief Either DCAM API or camera are in error state. */
		};

		/**
		 * @brief Keeps track of the state of the DCAM API and the camera.
		 */
		CameraState cameraState;
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR openCamera();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR closeCamera();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_TriggerDelay( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_ExposureTime( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_ImageWidth( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_ImageHeight( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_RowBytes( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_PixelType( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_Binning( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_SubarrayMode( bool& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_SubarrayHPos( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_SubarrayHSize( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_SubarrayVPos( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR getDcamProp_SubarrayVSize( double& value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_TriggerSource_External();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_TriggerSource_Internal();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_TriggerActive_Edge();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_TriggerPolarity_Positive();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_TriggerDelay( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_ExposureTime( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_PixelType( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_Binning( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_SubarrayMode_On();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_SubarrayMode_Off();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_SubarrayHPos( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_SubarrayHSize( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_SubarrayVPos( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR setDcamProp_SubarrayVSize( double value );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR openWait();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR closeWait();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR initBuffer( unsigned int numFrame );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR closeBuffer();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR startCaptureSeq();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR stopCaptureSeq();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR startWait( int timeout );
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR abortWait();
		
		/**
		 * @brief
		 * @param
		 * @return
		 * @detail
		 */
		SCAM_ERR readBufToFits();
};

#endif	// CAMERADEVICE_H
