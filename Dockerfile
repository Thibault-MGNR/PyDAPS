FROM nvidia/cuda:13.0.1-cudnn-devel-ubuntu24.04

LABEL version="0.0.2" \
      description="Proof of concept of a Finite Volume Solver running on GPU"

WORKDIR /app

RUN apt-get update && \
    apt-get install -y build-essential \
    cmake \
    git \
    gdb \
    cuda-nsight-systems-13-0

RUN git clone https://gitlab.onelab.info/gmsh/gmsh.git /tmp/gmsh && \
    cd /tmp/gmsh && \
    mkdir build && \
    cd build && \
    cmake -DENABLE_BUILD_SHARED=ON -DENABLE_FLTK=OFF -DENABLE_PETSC=OFF -DCMAKE_INSTALL_PREFIX=/usr/local .. && \
    cmake -DENABLE_BUILD_SHARED=ON -DENABLE_FLTK=OFF -DENABLE_PETSC=OFF -DCMAKE_INSTALL_PREFIX=/usr/local .. && \
    make -j$(nproc) && \
    make install && \
    rm -rf /tmp/gmsh && \
    cd /app && \
    git clone https://github.com/gabime/spdlog.git && \
    cd spdlog && mkdir build && cd build && \
    cmake .. && cmake --build .

#Recherche plus large de l'exécutable nsys et création du lien symbolique
RUN ln -sf /usr/local/cuda-13.0/bin/nsys /usr/local/bin/nsys

ENV LD_LIBRARY_PATH="/usr/local/lib:${LD_LIBRARY_PATH}"

ENV DEBUGINFOD_URLS=""

# pour que CMake cherche dans /usr/local
ENV CMAKE_PREFIX_PATH="/usr/local"  

# ENV Gmsh_DIR=/usr/local/share/gmsh

# Image creation: docker build -t fvm_gpu_explore:0.0.2 .
# Container creation: docker run --gpus all -it --name fvm_gpu_dev_v0.0.4 --mount type=bind,src=/prj/fv_cuda_explorer,dst=/app fvm_gpu_explore:0.0.2
# docker run --gpus all --cap-add=SYS_ADMIN --security-opt seccomp=unconfined -it --name fvm_gpu_dev_v0.0.4 --mount type=bind,src=/prj/fv_cuda_explorer,dst=/app fvm_gpu_explore:0.0.2