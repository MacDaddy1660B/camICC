/**
 * @file TimingDevice.hpp
 * @brief Declaration of the TimingDevice class.
 * @details More details.
 *
 * @author Gordon A. MacDonald, Ph.D
 * @date October, 2026
 */

#ifndef TIMINGDEVICE_H
#define TIMINGDEVICE_H

#include <cstdint>

#include "Soonercam.hpp"

// Jxi2 headers
#include "precomp.h"
#include "regdef.h"
#include "dpdef.h"


class TimingDevice {
	private:
		JXI2_STATUS		status;
		HANDLE			handle;
		BYTE			*BASE;

		/**
		 * @brief Gets value at address in Dual-Port RAM.
		 * @param unsigned char addr The DP RAM address to access.
		 * @return unsigned char The value read from DP RAM.
		 *
		 * @detail This method will not check for errors, and it
		 * will return whatever the contents in DP RAM at
		 * address addr. Instead, it can be used at the class
		 * level to check for errors.  It blocks for 1 microsecond
		 * after setting the DP RAM address to access. 
		 */
		SCAM_ERR _getDpRam( std::uint8_t addr, std::uint8_t& value );

		/**
		 * @brief Sets value at address in the Dual-port RAM.
		 * @param unsigned char addr A valid DP RAM address.
		 * @param unsigned char value The value to set at addr.
		 * @return SCAM_SUCCESS on success or SCAM_FAIL on failure.
		 *
		 * @detail This method will check if value was successfully 
		 * written to DP RAM and exit with an appropriate return
		 * code if successful or not. It also blocks for a micro-
		 * second after setting the DP address port, and then blocks
		 * for an additional microsecond after setting the DP RAM
		 * to value.
		 */
		SCAM_ERR _setDpRam( std::uint8_t addr, std::uint8_t value);

	public:
		/**
		 * @brief TimingDevice constructor.
		 *
		 * @detail Currently all it does is sets timingState to closed.
		 */
		TimingDevice();

		/**
		 * @brief TimingDevice destructor.
		 */
		~TimingDevice();

		/**
		 * @brief Scoped enum used for keeping track of the
		 * state of the Timing card.
		 */
		enum class TimingState {
			OPEN,	/** @brief Timing card opened. */
			CLOSED,	/** @brief Timing card not open */
			ERROR	/** @brief Timing card in error state. */
		};
		
		/**
		 * @brief Keeps track of the timing card state.
		 */
		TimingState timingState;

		/**
		 * @brief Opens the Brandywine timing card.
		 * @return JXI2_STATUS indicating the status of the open operation.
		 */
		SCAM_ERR openTimingDevice();

		/**
		 * @brief Closes the Brandywine timing card.
		 * @return SCAM_SUCCESS on success or SCAM_FAIL on failure.
		 */
		SCAM_ERR closeTimingDevice();

		/**
		 * @brief Gets the value stored in the match registers.
		 * @return unsigned short The match time stored in bit-coded decimal.
		 *
		 * @detail These are the 1ms -- 1us match registers.
		 */
		SCAM_ERR getMatchReg( std::uint16_t& value);
		
		/**
		 * @brief Sets the value in the match registers.
		 * @param unsigned short The match time to set, in bit-coded decimal.
		 * @return void
		 *
		 * @detail These are the 1ms -- 1us match registers.
		 */
		SCAM_ERR setMatchReg( std::uint16_t value );
		
		/**
		 * @brief Sets the match time in DP RAM to the 100 and 10 millisecond
		 * place.
		 * @param unsigned char The match time to set, in bit-coded decimal.
		 * @return SCAM_ERR
		 */
		SCAM_ERR setDpRam_Msec100_Msec10( std::uint8_t value );
		
		/**
		 * @brief Sets the match time in DP RAM to the ones and tens of second place.
		 * @param unsigned char The match time to set, in bit-coded decimal.
		 * @return SCAM_ERR
		 */
		SCAM_ERR setDpRam_SS( std::uint8_t value );
		
		/**
		 * @brief Sets the match time in DP RAM to the ones and tens of minutes place.
		 * @param unsigned char The match time to set, in bit-coded decimal.
		 * @return SCAM_ERR
		 */
		SCAM_ERR setDpRam_MM( std::uint8_t value );
		
		/**
		 * @brief Sets the match time in DP RAM to the ones and tens of minutes place.
		 * @param unsigned char The match time to set, in bit-coded decimal.
		 * @return SCAM_ERR
		 */
		SCAM_ERR setDpRam_HH( std::uint8_t value );
		
		/**
		 * @brief Sets the match time in DP RAM to the ones and tens of days place.
		 * @param unsigned char The match time to set, in bit-coded decimal.
		 * @return SCAM_ERR
		 */
		SCAM_ERR setDpRam_D1D0( std::uint8_t value );
		
		/**
		 * @brief Sets the match time in DP RAM to the hundreds of days place.
		 * @param unsigned char The match time to set, in bit-coded decimal.
		 * @return SCAM_ERR
		 */
		SCAM_ERR setDpRam_XD2( std::uint8_t value );
		
		/**
		 * @brief Set extended time match interrupt.
		 * @return SCAM_SUCCESS on success or SCAM_FAIL on failure.
		 */
		SCAM_ERR setMatchExt();
		
		/**
		 * @brief Clear extended time match interrupt.
		 * @return SCAM_SUCCESS on success or SCAM_FAIL on failure.
		 */
		SCAM_ERR clearMatchExt();
		
		/**
		 * @brief Reset time match bit.
		 * @return SCAM_SUCCESS on success or SCAM_FAIL on failure.
		 */
		SCAM_ERR resetMatch();
		
		/**
		 * @brief Poll until match goes high, or timeout.
		 * @param unsigned int timeout The timeout in bit-coded decimal.
		 * @return int???? MATCH or TIMEOUT.
		 */
		SCAM_ERR pollForMatch( std::uint64_t timeout, TIMEDEV_MATCH_STATUS& status );
};

#endif	// TIMINGDEVICE_H
