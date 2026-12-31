# The 32-bit ARM Linux build's toolchain: Debian trixie's armhf cross compiler (on an x86-64 or ARM64 host), and
# SDL 3.4.22, the Windows release's, for systems without a desktop: KMSDRM video and ALSA sound, no X11, Wayland or
# udev (without udev SDL finds the controllers itself). Mesa's and ALSA's armhf libraries are there for build.sh's
# INSTALLDIR.
#   docker build -t cvs2-linux-armhf tools/linux-arm
FROM debian:trixie-slim
RUN dpkg --add-architecture armhf && apt-get update && apt-get install -y --no-install-recommends \
        crossbuild-essential-armhf cmake ninja-build pkg-config python3 wget ca-certificates patchelf \
        libdrm-dev:armhf libgbm-dev:armhf libegl-dev:armhf libgl-dev:armhf libgles-dev:armhf libasound2-dev:armhf \
        libgl1:armhf libegl1:armhf libegl-mesa0:armhf libgl1-mesa-dri:armhf libgbm1:armhf \
    && rm -rf /var/lib/apt/lists/*
COPY armhf.cmake /opt/armhf.cmake
RUN wget -q -O /tmp/sdl3.tar.gz https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz \
    && echo "60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427  /tmp/sdl3.tar.gz" | sha256sum -c \
    && mkdir /tmp/sdl3 && tar -xzf /tmp/sdl3.tar.gz -C /tmp/sdl3 --strip-components=1 \
    && cmake -S /tmp/sdl3 -B /tmp/sdl3/build -G Ninja -DCMAKE_TOOLCHAIN_FILE=/opt/armhf.cmake \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/opt/sdl3 -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TESTS=OFF \
        -DSDL_EXAMPLES=OFF -DSDL_UNIX_CONSOLE_BUILD=ON -DSDL_KMSDRM=ON -DSDL_ALSA=ON -DSDL_X11=OFF -DSDL_WAYLAND=OFF \
        -DSDL_PULSEAUDIO=OFF -DSDL_PIPEWIRE=OFF -DSDL_LIBUDEV=OFF \
    && ninja -C /tmp/sdl3/build install \
    && rm -rf /tmp/sdl3 /tmp/sdl3.tar.gz
WORKDIR /work
