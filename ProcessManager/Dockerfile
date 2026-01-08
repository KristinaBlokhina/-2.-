FROM alpine:latest

RUN apk add --no-cache gcc musl-dev

WORKDIR /app

COPY process_manager.c .

RUN gcc -static -o process_manager process_manager.c

# Створюємо порожній JSON файл, якщо він не існує
RUN echo '{"groups": []}' > process_groups.json

CMD ["./process_manager"]