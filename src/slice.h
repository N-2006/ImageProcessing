#ifndef SLICE_H
#define SLICE_H

/*
 * Baumann Nina
 * Leng Peiyi
 * Lin Tao
 * Petala Naya
 * Tang Zicheng M
 * Zhou Terry
*/

#include "Volume.h"
/**
 * @brief   Class for slice.
 * @details This class provides methods for slicing a volume.
 */
class Slice {
public:
/**
 * @brief Create a Orthographic Projection object
 * @details This method projects the volume to a 2D image using orthographic projection.
 * @param volume volume to be projected
 * @param minZ minimum z-index of the projection
 * @param maxZ maximum z-index of the projection
 * @return Image projected image
 */
    static Image createOrthographicProjection(const Volume& volume, int minZ, int maxZ);

    /**
     * @brief   Slice XZ
     * @details This method slices the volume in XZ plane.
     * @param volume     The volume to be sliced.
     * @param y          The y-index of the slice.
     * @return Image   The sliced image.
     */
    static Image sliceXZ(const Volume& volume, int y);

    /**
     * @brief   Slice YZ.
     * @details This method slices the volume in YZ plane.
     * @param volume     The volume to be sliced.
     * @param x          The x-index of the slice.
     * @return Image   The sliced image.
     */
    static Image sliceYZ(const Volume& volume, int x);
};


#endif // SLICE_H

