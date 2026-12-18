/**
 * @file Soonercam.h
 * @brief This is a set of error codes for use with the SoonerCam C++
 * interface.
 * @detail More details.
 *
 * @author Gordon A. MacDonald, Ph.D
 * @date October 2026
 */

#ifndef SOONERCAM_H
#define SOONERCAM_H

/**
 * @brief The index of the camera device to open.
 * @detail We don't anticipate having more than one
 * camera to open, so it's OK to define it here. If
 * the index changes for some reason, change it here.
 */
#define DCAM_IDEVICE_INDEX_OPEN		0

/**
 * @brief Enables or disables debug output.
 * @detail 0: disables debug output. 1: enables debug output.
 */
#define SCAM_DEBUG			1

/**
 * @brief An enum to track the status of API function calls.
 * @detail To be used with function returns. 
 */
enum SCAM_ERR
{
	SCAM_SUCCESS,
	SCAM_FAIL,
	SCAM_UNKNOWN,
};

/**
 * @brief An enum to track the status of the timer card match.
 * @detail To be used with function returns. 
 */
enum TIMEDEV_MATCH_STATUS
{
	TIMEDEV_MATCH_STATUS__NOTMATCH,
	TIMEDEV_MATCH_STATUS__MATCH,
	TIMEDEV_MATCH_STATUS__TIMEOUT,
};

#endif	// SOONERCAM_H
