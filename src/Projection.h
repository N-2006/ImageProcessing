#ifndef PROJECTION_H
#define PROJECTION_H

#include "Volume.h"
#include "Image.h"
/**
 * @brief   Class for projection.
 * @details This class provides methods for projection of a volume.
 * 
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
 */
class Projection {
public:

/**
 * @brief   Maximum intensity projection.
 * @details This method projects the volume to a 2D image using maximum intensity projection.
 * @param volume     The volume to be projected.
 * @param zStart    The starting z-index of the projection.
 * @param zEnd     The ending z-index of the projection.
 * @return Image   The projected image.
 */
    static Image maximumIntensityProjection(const Volume& volume, int zStart = 1, int zEnd = -1);

    /**
     * @brief   Minimum intensity projection.
     * @details This method projects the volume to a 2D image using minimum intensity projection.
     * @param volume     The volume to be projected.
     * @param zStart    The starting z-index of the projection.
     * @param zEnd     The ending z-index of the projection.
     * @return Image   The projected image.
     */
    static Image  minimumIntensityProjection(const Volume& volume, int zStart = 1, int zEnd = -1);

    /**
     * @brief   Average intensity projection.
     * @details This method projects the volume to a 2D image using average intensity projection.
     * @param volume     The volume to be projected.
     * @param zStart    The starting z-index of the projection.
     * @param zEnd     The ending z-index of the projection.
     * @return Image   The projected image.
     */
    static Image  averageIntensityProjection(const Volume& volume, int zStart = 1, int zEnd = -1);

    /**
     * @brief   Median intensity projection.
     * @details This method projects the volume to a 2D image using median intensity projection.
     * @param volume     The volume to be projected.
     * @param zStart    The starting z-index of the projection.
     * @param zEnd     The ending z-index of the projection.
     * @return Image   The projected image.
     */
    static Image medianIntensityProjection(const Volume& volume, int zStart = 1, int zEnd = -1); // New method
};


#endif // PROJECTION_H

