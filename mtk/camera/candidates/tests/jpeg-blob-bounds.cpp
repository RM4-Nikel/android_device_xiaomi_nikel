#include "../batch4/jpg/feature/common/jpg/JPG1.0/JpegBlobBounds.h"
#include <assert.h>
int main() {
    // A 24-byte payload needs a separate 8-byte footer.
    for (size_t capacity = 0; capacity < 32; ++capacity)
        assert(!nikelJpegBlobFits(capacity, 8, 4, 8, 12));
    assert(nikelJpegBlobFits(32, 8, 4, 8, 12));
    assert(nikelJpegBlobFits(33, 8, 4, 8, 12));
    assert(!nikelJpegBlobFits(8, 8, 1, 0, 0));
    assert(nikelJpegBlobFits(8, 8, 0, 0, 0));
    const size_t maximum = static_cast<size_t>(-1);
    assert(!nikelJpegBlobFits(32, 8, maximum, 1, 24));
    assert(!nikelJpegBlobFits(maximum, 8, maximum - 8, 1, 0));
    assert(nikelJpegBlobFits(maximum, 8, maximum - 8, 0, 0));
}
