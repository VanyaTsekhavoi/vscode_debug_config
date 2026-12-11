FROM ubuntu:22.04
LABEL maintainer="Robert Robertson <mail>"

ARG UID
ARG GID
ARG USERNAME
ARG GROUPNAME

RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get upgrade -y \
    && apt-get install -y git

# Paste here any OS dependent link e.g (Linux): https://developer.arm.com/-/media/Files/downloads/gnu/15.2.rel1/binrel/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi.tar.xz
ARG TOOLCHAIN_URL="https://developer.arm.com/-/media/Files/downloads/gnu/15.2.rel1/binrel/arm-gnu-toolchain-15.2.rel1-x86_64-arm-none-eabi.tar.xz"
#REMOVE BELOW
ARG SDK_URL="https://github.com/varigit/freertos-variscite -b mcuxpresso_sdk_2.13.x-var01"

ARG TOOLCHAIN_PATH="/var-mcuxpresso"
ARG GCC_PATH="${TOOLCHAIN_PATH}/gcc-arm-none-eabi"


RUN \
    apt-get update && \
    apt-get install -y --no-install-recommends wget make cmake xz-utils build-essential astyle ruby clang-tidy git udev libusb-1.0-0 libudev1 libncurses5 libstdc++6 zlib1g


WORKDIR ${TOOLCHAIN_PATH}
RUN git clone ${SDK_URL} && \
    wget ${TOOLCHAIN_URL} && \
    mkdir ${GCC_PATH} && \
    tar xvf *.tar.xz --strip-components=1 -C ${GCC_PATH} && \
    rm *.tar.xz

RUN wget --post-data "accept_license_agreement=accepted" https://www.segger.com/downloads/jlink/JLink_Linux_x86_64.deb -O ./JLink.deb && \
    apt -y install ./JLink.deb || true && \
    rm -f ./JLink.deb

ENV PATH="${GCC_PATH}/bin:${PATH}"
ENV ARMGCC_DIR="${GCC_PATH}"

# Set locale
RUN locale-gen en_US.UTF-8
ENV LANG en_US.UTF-8
ENV LANGUAGE en_US:en
ENV LC_ALL en_US.UTF-8
# Set user
RUN groupadd --gid $GID $GROUPNAME
RUN useradd --uid $UID --gid $GID $USERNAME
RUN usermod --append --groups $GROUPNAME $USERNAME
RUN usermod --shell /bin/bash $USERNAME
RUN mkdir /home/$USERNAME && chown $USERNAME:$GROUPNAME /home/$USERNAME

USER $USERNAME
