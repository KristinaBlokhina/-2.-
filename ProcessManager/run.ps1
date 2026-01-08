# Простий запуск без docker-compose
Write-Host "=== Простий запуск Process Manager ===" -ForegroundColor Cyan

# Створення Docker образу
docker build -t process-manager-simple .

# Запуск контейнера
docker run -it `
  --name process-manager `
  --rm `
  --privileged `
  -v ${PWD}/data:/app/data `
  process-manager-simple

Write-Host "Контейнер зупинено" -ForegroundColor Yellow