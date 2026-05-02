FROM gcc:14

WORKDIR /app
COPY . .

RUN apt-get update && apt-get install -y make && rm -rf /var/lib/apt/lists/*
RUN make

CMD ["./build/aed_practicas"]
