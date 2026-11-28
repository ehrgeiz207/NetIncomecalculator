# Ready made environment with gcc compiler installed
FROM gcc:14.2 AS build

# Creates or opens the folder and works from inside it
WORKDIR /app

# Copies the file from computer
COPY netincome.c .

# Compiles the code
RUN gcc -static -o netincome netincome.c -lm

# Starts a second, independent build stage from scratch
FROM scratch
# Defines build-time argument
ARG VERSION=1.0
LABEL version="${VERSION}"
# Copy ONLY the compiled program from stage 1.
COPY --from=build /app/netincome /netincome

# Run as a non-root user (65534 = "nobody")
USER 65534:65534

#Sets the executable
ENTRYPOINT ["/netincome"]
