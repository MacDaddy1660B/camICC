#include <chrono>
#include <cstdint>
#include <format>
#include <iostream>
#include <thread>

#include "Soonercam.hpp"
#include "TimingDevice.hpp"

#include "precomp.h"
#include "regdef.h"
#include "dpdef.h"

using namespace std;


// Constructor
TimingDevice::TimingDevice() {
	this->timingState = TimingDevice::TimingState::CLOSED;
}


// Destructor
TimingDevice::~TimingDevice() {
	;
}


SCAM_ERR TimingDevice::openTimingDevice() {
	this->status = Jxi2OpenSyncclock( &this->handle, (PVOID*)&this->BASE );
	if (this->status != JXI2_STATUS_OK) {
#		if SCAM_DEBUG
		cout << "Could not open timing card.\n";
#		endif	// SCAM_DEBUG
		this->timingState = TimingDevice::TimingState::CLOSED;
		return SCAM_FAIL;
	} else {
		this->timingState = TimingDevice::TimingState::OPEN;
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::closeTimingDevice() {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	Jxi2CloseSyncclock(this->handle);
	this->timingState = TimingDevice::TimingState::CLOSED;
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::getMatchReg( uint16_t& value) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	value = *(volatile uint8_t*)(this->BASE + Match_Usec10_Usec1_Port) |
		( static_cast<uint16_t>(*(volatile uint8_t*)(this->BASE + Match_Msec1_Usec100_Port)) << 8);
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::setMatchReg( uint16_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	*(volatile uint8_t*)(this->BASE + Match_Usec10_Usec1_Port) =
		static_cast<unsigned char>(value | 0xff);
	*(volatile uint8_t*)(this->BASE + Match_Msec1_Usec100_Port) =
		static_cast<unsigned char>(value >> 8);
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::setDpRam_Msec100_Msec10( uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	if (this->_setDpRam( DP_Match_ht, value ) != SCAM_SUCCESS) {
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::setDpRam_SS( uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	if (this->_setDpRam( DP_Match_SS, value ) != SCAM_SUCCESS) {
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::setDpRam_MM( uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	if (this->_setDpRam( DP_Match_MM, value ) != SCAM_SUCCESS) {
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::setDpRam_HH( uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	if (this->_setDpRam( DP_Match_HH, value ) != SCAM_SUCCESS) {
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::setDpRam_D1D0( uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	if (this->_setDpRam( DP_Match_D1D0, value ) != SCAM_SUCCESS) {
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::setDpRam_XD2( uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	if (this->_setDpRam( DP_Match_XD2, value ) != SCAM_SUCCESS) {
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}


SCAM_ERR TimingDevice::setMatchExt() {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	*(volatile uint8_t*)(this->BASE + Control_Port) = Matchext_Enb;
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::clearMatchExt() {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	*(volatile uint8_t*)(this->BASE + Control_Port) = 0;
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::resetMatch() {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	*(volatile uint8_t*)(this->BASE + Status_Port) = Reset_Match;
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::pollForMatch( uint64_t timeout, TIMEDEV_MATCH_STATUS& status ) {
	
	unsigned int time;

	status = TIMEDEV_MATCH_STATUS__NOTMATCH;
	
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	
	do {
		time = *(volatile uint32_t*)(this->BASE + Sec10_Usec1_Port) |
			( static_cast<uint64_t>(*(volatile uint32_t*)(this->BASE + Year1_Min1_Port)) << 32);
	} while ( 
			( (*(volatile uint8_t*)(this->BASE + Status_Port) & Match) == 0) &&
			(time < timeout)
			);
	if ( (*(volatile uint8_t*)(this->BASE + Status_Port) & Match) ) {
		status = TIMEDEV_MATCH_STATUS__MATCH;
	} else {
		status = TIMEDEV_MATCH_STATUS__TIMEOUT;
	}
	return SCAM_SUCCESS;
}


// Private functions
SCAM_ERR TimingDevice::_getDpRam( uint8_t addr, uint8_t& value) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	*(volatile uint8_t*)(this->BASE + Dual_Port_Address_Port) = addr;
	this_thread::sleep_for(chrono::microseconds(1));
	value = *(volatile uint8_t*)(this->BASE + Dual_Port_Data_Port);
	return SCAM_SUCCESS;
}


SCAM_ERR TimingDevice::_setDpRam( uint8_t addr, uint8_t value ) {
	if (this->timingState != TimingDevice::TimingState::OPEN) {
#		if SCAM_DEBUG
		cout << "Timing card not open.\n";
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	}
	*(volatile uint8_t*)(this->BASE +Dual_Port_Address_Port) = addr;
	this_thread::sleep_for(chrono::microseconds(1));
	*(volatile uint8_t*)(this->BASE + Dual_Port_Data_Port) = value;
	this_thread::sleep_for(chrono::microseconds(1));
	if ( *(volatile uint8_t*)(this->BASE + Dual_Port_Data_Port) != value ) {
#		if SCAM_DEBUG
		cout << format("Failed to set DP RAM: addr={}, value={}", addr, value);
#		endif	// SCAM_DEBUG
		return SCAM_FAIL;
	} else {
		return SCAM_SUCCESS;
	}
}
