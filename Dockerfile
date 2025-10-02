FROM cuda:13.0.1-cudnn-devel-ubuntu24.04

LABEL version="0.0.1" \
      description="Proof of concept of a Finite Volume Solver running on GPU"

WORKDIR /app

RUN apt-get update && \
    apt-get install -y build-essential \
    cmake \
    gmsh