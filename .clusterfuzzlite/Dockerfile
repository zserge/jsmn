FROM gcr.io/oss-fuzz-base/base-builder

RUN apt-get update && apt-get install -y make

COPY . $SRC/project-10-fuzzing

WORKDIR $SRC/project-10-fuzzing

COPY .clusterfuzzlite/build.sh $SRC/build.sh

RUN chmod +x $SRC/build.sh
