/**
 * @file CameraDevice.cpp
 * @brief Implementation for the Soonercam CameraDevice class.
 *
 * @author Gordon A. MacDonald, Ph.D
 * @date October 2026
 */

#include <chrono>
#include <format>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

#include "Soonercam.hpp"
#include "CameraDevice.hpp"

// Cfitsio headers
// LONGLONG is defined in console4.h and we
// won't use it here. Cfitsio contains a LONGLONG
// typedef and we will use it instead.
#ifdef LONGLONG
	#undef LONGLONG
#endif	// LONGLONG
#include "fitsio.h"


using namespace std;


// Constructor
CameraDevice::CameraDevice(
		vector<chrono::utc_time<chrono::microseconds>>*
				tpVec, 
		float 		expTime,
		float 		cadence,
		unsigned int 	numFrames
		) {

	this->tpVec = tpVec;
	this->expTime = expTime;
	this->cadence = cadence;
	this->numFrames = numFrames;
	
	this->apiInit = {};
	this->apiInit.size = sizeof(apiInit);
	this->devOpen = {};
	this->devOpen.size = sizeof(devOpen);
	this->waitOpen = {};
	this->waitOpen.size = sizeof(waitOpen);
	this->waitStart = {};
	this->waitStart.size = sizeof(waitStart);
	this->waitStart.eventmask = DCAMWAIT_CAPEVENT_CYCLEEND; //CYCLEEND or TRANSFERRED or FRAMEREADY???
	this->capTransInfo = {};
	this->capTransInfo.size = sizeof(capTransInfo);
	this->bufferFrame = {};
	this->bufferFrame.size = sizeof(bufferFrame);
	this->cameraState = CameraDevice::CameraState::CLOSED;
}


// Destructor
CameraDevice::~CameraDevice() {
	if (this->cameraState == CameraDevice::CameraState::OPEN) {
		this->abortWait();
		this->stopCaptureSeq();
		this->closeWait();
		this->closeBuffer();
		this->closeCamera();
	}
}


SCAM_ERR CameraDevice::openCamera() {

	// Initialize the DCAM api.
	this->dcamErr = dcamapi_init( &this->apiInit );
	if ( failed(this->dcamErr) ) {
#		if SCAM_DBUG
		dcamcon_show_dcamerr( NULL, dcamErr, "dcamapi_init()" );
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}

	// If no devices were found, call dcamapi_uninit and
	// return with SCAM_FAIL.
	if ( this->apiInit.iDeviceCount == 0 ) {
		dcamapi_uninit();
		return SCAM_FAIL;
	}
	
	// Open the device speficied by DCAM_IDEVICE_INDEX_OPEN.
	// This  is just the first device, since we don't anticipate
	// attaching more than one camera. If it fails, call dcamapi_uninit
	// and return SCAM_FAIL.
	this->devOpen.index = DCAM_IDEVICE_INDEX_OPEN;
	this->dcamErr = dcamdev_open( &this->devOpen );
	if ( failed(this->dcamErr) ) {
#		if SCAM_DEBUG
		dcamcon_show_dcamerr(
				(HDCAM)(intptr_t)this->devOpen.index,
				this->dcamErr,
				"dcamdev_open()",
				"index is %d\n",
				this->devOpen.index
				);
#		endif	// SCAM_DEBUG
		dcamapi_uninit();
		return SCAM_FAIL;
	} else {
		this->hdcam = this->devOpen.hdcam;
#		if SCAM_DEBUG
		dcamcon_show_dcamdev_info( this->hdcam );
#		endif
		this->cameraState = CameraDevice::CameraState::OPEN;
		return SCAM_SUCCESS;
	}
}


SCAM_ERR CameraDevice::closeCamera() {
	if ( this->cameraState != CameraDevice::CameraState::OPEN ) {
#		if SCAM_DEBUG
		cout << "Camera state is not open" << endl;
#		endif	//SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcamdev_close( this->hdcam );
		if ( failed(this->dcamErr) ) {
			return SCAM_FAIL;
		} else {
			this->dcamErr = dcamapi_uninit();
			if ( failed(this->dcamErr) ) {
#				if SCAM_DEBUG
				cout << "Could not uninit DCAM API.";
#				endif	//SCAM_DEBUG
				return SCAM_FAIL;
			} else {
				this->cameraState = CameraDevice::CameraState::CLOSED;
				return SCAM_SUCCESS;
			}
		}
	}
}


SCAM_ERR CameraDevice::getDcamProp_TriggerDelay( double& value ) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_TRIGGERDELAY,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_ExposureTime( double& value ) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_EXPOSURETIME,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_ImageWidth( double& value ) {
	 return this->_bridge_getDcamProp(
			DCAM_IDPROP_IMAGE_WIDTH,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_ImageHeight( double& value ) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_IMAGE_HEIGHT,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_RowBytes( double& value ) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_IMAGE_ROWBYTES,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_PixelType( double& value ) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_IMAGE_PIXELTYPE,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_Binning( double& value ) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_BINNING,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_SubarrayMode( bool& value ) {
	
	double		dval;

	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = this->_getDcamProp(
				DCAM_IDPROP_SUBARRAYMODE,
				dval
				);
		if( failed(this->dcamErr) ) {
			return SCAM_FAIL;
		} else {
			switch ( static_cast<int>(dval) ) {
				case DCAMPROP_MODE__ON:
					value = true;
					break;
				case DCAMPROP_MODE__OFF:
					value = false;
					break;
				default:
					return SCAM_FAIL;
			}
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::getDcamProp_SubarrayHPos( double& value) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_SUBARRAYHPOS,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_SubarrayHSize( double& value) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_SUBARRAYHSIZE,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_SubarrayVPos( double& value) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_SUBARRAYVPOS,
			value
			);
}


SCAM_ERR CameraDevice::getDcamProp_SubarrayVSize( double& value) {
	return this->_bridge_getDcamProp(
			DCAM_IDPROP_SUBARRAYVSIZE,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_TriggerSource_External() {
	return this->_bridge_setDcamProp(DCAM_IDPROP_TRIGGERSOURCE,
			DCAMPROP_TRIGGERSOURCE__EXTERNAL
			);
}


SCAM_ERR CameraDevice::setDcamProp_TriggerSource_Internal() {
	return this->_bridge_setDcamProp(DCAM_IDPROP_TRIGGERSOURCE,
			DCAMPROP_TRIGGERSOURCE__INTERNAL
			);
}


SCAM_ERR CameraDevice::setDcamProp_TriggerActive_Edge() {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_TRIGGERACTIVE,
			DCAMPROP_TRIGGERACTIVE__EDGE
			);
}


SCAM_ERR CameraDevice::setDcamProp_TriggerPolarity_Positive() {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_TRIGGERPOLARITY,
			DCAMPROP_TRIGGERPOLARITY__POSITIVE
			);
}


SCAM_ERR CameraDevice::setDcamProp_TriggerDelay( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_TRIGGERDELAY,
			value 
			);
}


SCAM_ERR CameraDevice::setDcamProp_ExposureTime( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_EXPOSURETIME,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_PixelType( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_IMAGE_PIXELTYPE,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_Binning( double value) {
	return  this->_bridge_setDcamProp(
			DCAM_IDPROP_BINNING,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_SubarrayMode_On() {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_SUBARRAYMODE,
			DCAMPROP_MODE__ON
			);
}


SCAM_ERR CameraDevice::setDcamProp_SubarrayMode_Off() {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_SUBARRAYMODE,
			DCAMPROP_MODE__OFF
			);
}


SCAM_ERR CameraDevice::setDcamProp_SubarrayHPos( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_SUBARRAYHPOS,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_SubarrayHSize( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_SUBARRAYHSIZE,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_SubarrayVPos( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_SUBARRAYVPOS,
			value
			);
}


SCAM_ERR CameraDevice::setDcamProp_SubarrayVSize( double value) {
	return this->_bridge_setDcamProp(
			DCAM_IDPROP_SUBARRAYVSIZE,
			value
			);
}


SCAM_ERR CameraDevice::openWait() {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." <<endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->waitOpen.hdcam = this->hdcam;
		this->dcamErr = dcamwait_open( &this->waitOpen );
		if ( failed(this->dcamErr) )  {
#			if SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcamwait_open()" );
#			endif	// SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			this->hwait = this->waitOpen.hwait;
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::closeWait() {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." <<endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcamwait_close( this->hwait );
		if ( failed(this->dcamErr) )  {
#			if SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcamwait_close()" );
#			endif	// SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			this->hwait = this->waitOpen.hwait;
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::initBuffer( unsigned int numFrame) {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." <<endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcambuf_alloc( this->hdcam, numFrame );
		if ( failed(this->dcamErr) )  {
#			if SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcambuf_alloc()" );
#			endif	// SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::closeBuffer() {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." <<endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcambuf_release( this->hdcam );
		if ( failed(this->dcamErr) )  {
#			if SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcambuf_release()" );
#			endif	// SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::startCaptureSeq() {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcamcap_start( this->hdcam, DCAMCAP_START_SNAP );
		if ( failed(this->dcamErr) ) {
#if			SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcamcap_start()");
#endif			//SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::stopCaptureSeq() {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcamcap_stop( this->hdcam );
		if ( failed(this->dcamErr) ) {
#if			SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcamcap_start()");
#endif			//SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::startWait( int timeout) {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->waitStart.timeout = timeout;
		this->dcamErr = dcamwait_start( this->hwait, &this->waitStart );
		if ( failed(this->dcamErr) ) {
#if			SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcamwait_start()");
#endif			//SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::abortWait() {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = dcamwait_abort( this->hwait );
		if ( failed(this->dcamErr) ) {
#if			SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcamwait_start()");
#endif			//SCAM_DEBUG
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::readBufToFits() {
	// Double for getting DCAM_IDPROP values
	double			value=0.0;
	// Number of bytes in an image row.
	int			rowBytes=0;

	// FITS file declarations
	// For opening/closing file pointers and tracking ststus
	fitsfile*		fitsPtr;
	int			fitsStatus=0;
	// For creating images and HDUs
	string			fitsFilename,
				fitsErrMsg(31, '\0'),
				dateObs;
	int			naxis=2;
	vector<long>		naxes(2);
	// For writing images
	long			firstPixel=1,
				nElements;
	// For header cards
	unsigned short		bzero=32768,
				bscale=1;
	float			setExpTime;

	
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	
	// Get capture transfer info.
	this->dcamErr = this->_captureTransferInfo();
	if ( failed(this->dcamErr) ) {
		return SCAM_FAIL;
	}

#	if SCAM_DEBUG
	cout << format("Frames in buffer: {}\n", this->capTransInfo.nFrameCount);
#	endif	// SCAM_DEBUG
	
	// Get image dimensions
	if ( getDcamProp_ImageWidth(value) ) {
#		if SCAM_DEBUG
		cout << "Failed to get image width.\n";
#		endif	//SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		naxes[0] = static_cast<int>(value);
	}
	if ( getDcamProp_ImageHeight(value) ) {
#		if SCAM_DEBUG
		cout << "Failed to get image height.\n";
#		endif	//SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		naxes[1] = static_cast<int>(value);
	}
	nElements = accumulate( naxes.begin(), naxes.end(), 1L, multiplies<long>() );
#	if SCAM_DEBUG
	cout << format("naxes: [{}, {}], nElements: {}\n", naxes[0], naxes[1], nElements );
#	endif	// SCAM_DEBUG
	
	// Get the number of bytes in a row.
	if ( getDcamProp_RowBytes(value) ) {
#		if SCAM_DEBUG
		cout << "Failed to get row bytes.\n";
#		endif	//SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		rowBytes = static_cast<int>(value);
	}
	// Get pixel type.
	if ( getDcamProp_PixelType(value) ) {
#		if SCAM_DEBUG
		cout << "Failed to get pixel type.\n";
#		endif	//SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		if ( static_cast<int>(value) != DCAM_PIXELTYPE_MONO16 ) {
#			if SCAM_DEBUG
			cout << "Pixel types other than DCAM_PIXELTYPE_MONO16 unsupported.\n";
#			endif	// SCAM_DEBUG
			return SCAM_FAIL;
		}
	}
	
	// Get the set exposure time.
	if ( getDcamProp_ExposureTime(value) ) {
#		if SCAM_DEBUG
		cout << "Failed to get exposure time.\n";
#		endif	//SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		setExpTime = value;
	}
	
	// Allocate a new image buffer and fill with zeros.
	vector<uint16_t> imgBuf(nElements, 0);
	
	// Finish setting up bufferFrame
	this->bufferFrame.buf		= (void*)imgBuf.data();
	this->bufferFrame.rowbytes	= rowBytes;
	this->bufferFrame.left		= 0;
	this->bufferFrame.top		= 0;
	this->bufferFrame.width		= naxes[0];
	this->bufferFrame.height	= naxes[1];
	
	// Loop through frames.
	for( int iFrame=0; iFrame < capTransInfo.nFrameCount; iFrame++ ) {
		// Clear image buffer on second and higher iterations.
		if ( iFrame != 0 ) {
			imgBuf.clear();
		}
		
		// Set frame number in buffer.
		bufferFrame.iFrame = iFrame;
		
		// Access the image.
		this->dcamErr = dcambuf_copyframe( this->hdcam, &this->bufferFrame );
		if ( failed(this->dcamErr) ) {
#			if SCAM_DEBUG
			dcamcon_show_dcamerr( this->hdcam, this->dcamErr, "dcambuf_copyframe()");
#			endif	// SCAM_DEBUG
			continue;
		}
		
		// Construct filename.
		fitsFilename.clear();
		fitsFilename = format("{}_{}.fits.gz", (this->tpVec)->front(), iFrame);
#		if SCAM_DEBUG
		cout << format("Fits file will be: {}\n", fitsFilename);
#		endif	// SCAM_DEBUG
		
		// Open fits file.
		fits_create_file( &fitsPtr, fitsFilename.c_str(), &fitsStatus );
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		// Create image.
		fits_create_img( fitsPtr, SHORT_IMG, naxis, naxes.data(), &fitsStatus );
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		// Compress the image.
		fits_set_compression_type( fitsPtr, GZIP_1, &fitsStatus );
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		// Write some header cards.
		dateObs.clear();
		dateObs = format("{:%FT%T}", *next((this->tpVec)->begin(), iFrame) );
		fits_write_key( fitsPtr,  TSTRING, "DATE-OBS",  (void*)dateObs.c_str(),  "Exposure start time", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		fits_write_key( fitsPtr,  TUSHORT,  "BZERO",  &bzero, "", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		fits_write_key( fitsPtr,  TUSHORT,  "BSCALE",  &bscale,  "", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		fits_write_key( fitsPtr,  TFLOAT,  "EXPTIME",  &setExpTime,  "Exposure time", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		fits_write_key( fitsPtr,  TFLOAT,  "CADENCE",  &this->cadence,  "Frame cadence", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		fits_write_key( fitsPtr,  TUINT,  "NFRAME",  &iFrame,  "Frame seq number", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		fits_write_key( fitsPtr,  TUINT,  "TOTFRAME",  &this->numFrames,  "Total frames in seq", &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		// Write-out the image.
		fits_write_img( fitsPtr, TUSHORT, firstPixel, nElements, (void*)imgBuf.data(), &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG
		
		// Close the fits file.
		fits_close_file( fitsPtr, &fitsStatus);
#		if SCAM_DEBUG
		fits_get_errstatus( fitsStatus, fitsErrMsg.data() );
		cout << format("fitsStatus={}: {}\n", fitsStatus, fitsErrMsg);
#		endif	// SCAM_DEBUG	
	}	// Loop through frames.

	return SCAM_SUCCESS;
}


/*
 * Private functions.
 */
SCAM_ERR CameraDevice::_bridge_getDcamProp( DCAMIDPROP idProp, double &value) {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = this->_getDcamProp( idProp, value );
		if( failed(this->dcamErr) ) {
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


SCAM_ERR CameraDevice::_bridge_setDcamProp( DCAMIDPROP idProp, double value) {
	if (this->cameraState != CameraDevice::CameraState::OPEN) {
#		if SCAM_DEBUG
		cout << "Camera state is not open." << endl;
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		this->dcamErr = this->_setDcamProp( idProp, value );
		if( failed(this->dcamErr) ) {
			return SCAM_FAIL;
		} else {
			return SCAM_SUCCESS;
		}
	}
}


DCAMERR CameraDevice::_getDcamProp( DCAMIDPROP idProp, double &value) {

	this->dcamErr = dcamprop_getvalue( this->hdcam, idProp, &value);
	if ( failed(this->dcamErr) ) {
#		if SCAM_DEBUG
		dcamcon_show_dcamerr(
				this->hdcam,
				this->dcamErr,
				"dcamprop_getvalue()",
				format("{}: {}", idProp, value).c_str()
				);
#		endif	// SCAM_DEBUG
	}
	return this->dcamErr;
}


DCAMERR CameraDevice::_setDcamProp( DCAMIDPROP idProp, double value) {

	this->dcamErr = dcamprop_setvalue( this->hdcam, idProp, value);
	if ( failed(this->dcamErr) ) {
#		if SCAM_DEBUG
		dcamcon_show_dcamerr(
				this->hdcam,
				this->dcamErr,
				"dcamprop_setvalue()",
				format("{}: {}", idProp, value).c_str()
				);
#		endif	// SCAM_DEBUG
	}
	return this->dcamErr;
}

DCAMERR CameraDevice::_captureTransferInfo() {

	this->dcamErr = dcamcap_transferinfo( this->hdcam, &this->capTransInfo);
	if ( failed(this->dcamErr) ) {
#		if SCAM_DEBUG
		dcamcon_show_dcamerr(
				this->hdcam,
				this->dcamErr,
				"dcamcap_transinfo()"
				);
#		endif	// SCAM_DEBUG
	}
	return this->dcamErr;
}
