# Use an official Ubuntu base image (LTS recommended)
FROM debian:12.10-slim

# Avoid interactive prompts during package installation
ENV DEBIAN_FRONTEND=noninteractive

# Install build tools (C++, CMake) and OpenCV library
# wget and unzip might be needed if fetching assets or specific libs later
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    libopencv-dev \
    wget \
    unzip \
    && apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Set the working directory inside the container
WORKDIR /app

# Copy CMakeLists.txt first to leverage Docker layer caching for dependencies
COPY CMakeLists.txt ./

# Copy the rest of the source code
COPY main.cpp ./

# Build the application inside the container
# Creates the executable 'shape_detector' in /app
RUN cmake . && \
    make

# Set the entrypoint to run the compiled application
# The image path will be provided as an argument during 'docker run'
ENTRYPOINT ["./shape_detector"]
