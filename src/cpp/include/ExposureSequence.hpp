/**
 * @file ExposureSequence.hpp
 * @brief Defines the exposure sequence class.
 * @details More details.
 *
 * @author Gordon A. MacDonald, Ph.D
 * @date October 2026
 */

#include <string>

#include "CameraDevice.hpp"
#include "TimingDevice.hpp"

#ifndef EXPOSURESEQUENCE_H
#define EXPOSURESEQUENCE_H

class ExposureSequence {
	private:
		/**
		 * @brief The exposure start time.
		 */
		std::string	expSeqStart;

		/**
		 * @brief The exposure time.
		 */
		float		expTime;

		/**
		 * @brief The imagge cadence.
		 */
		float		cadence;

		/**
		 * @brief The number of frames requested
		 * for the sequence.
		 */
		unsigned int	numFrames;

		/**
		 * @brief A vector of timepoints at which to commence an exposure.
		 * @details These are the chrono::utc_time equivalent of tpVecBcdP.
		 */
		std::unique_ptr<std::vector<std::chrono::utc_time<std::chrono::microseconds>>>
				tpVecUtcP;

		/**
		 * @brief A vector of bit-coded decimals representing
		 * when to commence an exposure.
		 * @details These are the BCD version of tpVecUtcP.
		 */
		std::unique_ptr<std::vector<uint64_t>>
				tpVecBcdP;

		/**
		 * @brief The timing device composed with this class.
		 */
		TimingDevice	timingDevice;

		/**
		 * @brief The camera devices composed with this class.
		 */
		CameraDevice	cameraDevice;

	public:
		/**
		 * @brief The ExposureSequence constructor.
		 */
		ExposureSequence(
				std::string expSeqStart,
				float expTime,
				float cadence,
				unsigned int numFrames
				);
		
		/**
		 * @brief The ExposureSequence destructor.
		 */
		~ExposureSequence();
		
		/**
		 * @brief Opens and sets up both the TimingDevice
		 * and CameraDevice.
		 */
		SCAM_ERR openDevices();
		
		/**
		 * @brief Closes both TimingDevice and
		 * CameraDevice.
		 */
		SCAM_ERR closeDevices();
};

#endif	// EXPOSURESEQUENCE_H
