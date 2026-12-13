FROM gcc:latest
WORKDIR /app
COPY main.cpp .
RUN g++ -O2 main.cpp -o server
EXPOSE 8080
CMD ["./server"]
