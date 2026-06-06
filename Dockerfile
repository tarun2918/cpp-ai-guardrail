# 1. Use a super lightweight Linux environment
FROM alpine:latest

# 2. Install the C++ compiler and curl on the cloud server
RUN apk add --no-cache g++ make curl

# 3. Create a working folder inside the server
WORKDIR /app

# 4. Copy all your code from GitHub into the server
COPY . .

# 5. Compile the C++ code into a Linux executable
RUN g++ -std=c++11 main.cpp -o gateway

# 6. Open port 8080 to the internet
EXPOSE 8080

# 7. Start the server!
CMD ["./gateway"]