# 11. Save images as JPEG with stb_image_write

## Context

The client's screening room only opens JPEG files, so `make run` must write a JPEG. LodePNG (ADR 8) only handles PNG. As for PNG, we want a library that builds the same way in the dev container, the CI and on any machine, without system packages, and a test that reads the file back.

Alternatives considered:
- **libjpeg-turbo**: the reference implementation, fast, encodes and decodes, but a system library to install and link, which ADR 8 already turned down for libpng.
- **TooJpeg**: one small `.cpp`, but it only writes: tests could not read the file back.
- **jpeg-compressor (jpge / jpgd)**: a `.cpp` and a `.h` for each direction, encodes and decodes, but little used and with no releases either.
- **stb_image_write + stb_image**: two single-file headers from the same public-domain repository. stb_image_write writes JPEG (we set it aside for PNG only because it could not read back); stb_image reads JPEG, so the test can decode what we wrote.

## Decision

We use `stb_image_write.h` to write JPEG and `stb_image.h` to read it back in the tests, fetched with `FetchContent` at a pinned commit (`6b5799b`, from 19 November 2026), since stb has no releases and no CMake project. The headers are declared as system includes, so their code does not trip our warnings. `JpegSaver` is a new `ImageSaver`, next to `PngSaver`: it turns each `Colour` into 8-bit RGB and calls `stbi_write_jpg` with quality 95. `main` picks the saver; the renderer does not change.

## Status

Accepted

## Consequences

- The screening room can open our images, and the PNG saver stays available.
- No system library: the build works the same everywhere.
- JPEG is lossy: the test cannot compare exact bytes, only the size and the colours within a tolerance.
- Header-only libraries need `STB_IMAGE_WRITE_IMPLEMENTATION` (or `STB_IMAGE_IMPLEMENTATION`) defined in exactly one `.cpp` file each.
- Pinning a commit instead of a release means we update it by hand.
