New-Item -ItemType Directory -Force -Path build | Out-Null

$commonFlags = @("-std=c11", "-Wall", "-Wextra", "-Werror", "-Iinclude")

gcc @commonFlags src/graph.c src/hash.c src/stack.c src/student.c src/main.c -o build/learning_platform.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

gcc @commonFlags src/graph.c src/hash.c src/stack.c src/student.c tests/test_platform.c -o build/test_platform.exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Build succeeded: build/learning_platform.exe and build/test_platform.exe"
