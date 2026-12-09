# Executa todos os testes do projeto em uma pasta temporaria.
# Uso: powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1
# Opcional: -Compilador "C:\msys64\ucrt64\bin\g++.exe"
param(
    [string]$Compilador = "g++"
)

$ErrorActionPreference = "Stop"
$raiz = Split-Path -Parent $PSScriptRoot
$flags = @("-std=c++11", "-Wall", "-Wextra", "-Werror")
$work = Join-Path ([System.IO.Path]::GetTempPath()) ("inventario_rpg_testes_" + $PID)
$localOriginal = (Get-Location).Path

function Exigir {
    param([bool]$condicao, [string]$mensagem)
    if (-not $condicao) { throw $mensagem }
}

function ExigirTexto {
    param([string]$texto, [string]$trecho, [string]$contexto)
    if ($texto.IndexOf($trecho) -lt 0) {
        throw "$contexto`: texto esperado nao encontrado: $trecho"
    }
}

function Compilar {
    param(
        [string]$nome,
        [string[]]$fontes,
        [string]$saida,
        [string[]]$compilacao = @(),
        [string[]]$extras = @()
    )
    $argumentos = $compilacao + @("-I$raiz/include") + $fontes + $extras + @("-o", $saida)
    & $Compilador @argumentos
    if ($LASTEXITCODE -ne 0) { throw "Falha ao compilar $nome" }
    Write-Host "OK: compilou $nome"
}

function Rodar {
    param([string]$nome, [string]$executavel, [string]$dir = $work)
    Push-Location $dir
    try {
        & $executavel
        $codigo = $LASTEXITCODE
    } finally {
        Pop-Location
    }
    if ($codigo -ne 0) { throw "Falha no teste $nome (codigo $codigo)" }
}

function PrepararCenario {
    param([string]$nome)
    $dir = Join-Path $work ("cenario_" + $nome)
    New-Item -ItemType Directory -Force $dir | Out-Null
    Copy-Item (Join-Path $work "sistema.exe") (Join-Path $dir "sistema.exe") -Force
    return $dir
}

function ExecutarSistema {
    param([string]$dir, [string]$entrada)
    Push-Location $dir
    try {
        $saida = & cmd.exe /c "sistema.exe < `"$entrada`""
        $codigo = $LASTEXITCODE
    } finally {
        Pop-Location
    }
    if ($codigo -ne 0) { throw "Falha ao executar o sistema em $dir (codigo $codigo)" }
    return (@($saida) -join "`n")
}

function TestarArquivoCorrompido {
    param([string]$nome, [string]$mensagem)
    $dir = PrepararCenario $nome
    $dados = Join-Path $dir "dados.txt"
    Copy-Item (Join-Path $raiz "exemplos/$nome.txt") $dados
    $antes = (Get-FileHash $dados -Algorithm SHA256).Hash
    $saida = ExecutarSistema $dir (Join-Path $raiz "exemplos/sem_arquivo.txt")
    $depois = (Get-FileHash $dados -Algorithm SHA256).Hash
    ExigirTexto $saida $mensagem $nome
    ExigirTexto $saida "AVISO: o arquivo de dados nao sera sobrescrito nesta sessao." $nome
    Exigir ($antes -eq $depois) "$nome`: o arquivo principal foi alterado"
    Exigir (-not (Test-Path (Join-Path $dir "dados.txt.bak"))) "$nome`: backup inesperado"
    Write-Host "OK: $nome preservado"
}

try {
    if (-not (Get-Command $Compilador -ErrorAction SilentlyContinue)) {
        throw "Compilador nao encontrado: $Compilador. Adicione o g++ ao PATH."
    }
    New-Item -ItemType Directory -Force $work | Out-Null

    $src = Join-Path $raiz "src"
    $fontesBase = @(
        (Join-Path $src "Item.cpp"),
        (Join-Path $src "Inventario.cpp"),
        (Join-Path $src "Personagem.cpp")
    )
    $fontesDominio = @((Join-Path $raiz "testes/dominio.cpp")) + $fontesBase
    $fontesInterface = @((Join-Path $raiz "testes/interface.cpp")) + $fontesBase + @(
        (Join-Path $src "Repositorio.cpp"),
        (Join-Path $src "Menu.cpp")
    )
    $fontesPersistencia = @((Join-Path $raiz "testes/persistencia.cpp")) + $fontesBase + @((Join-Path $src "Repositorio.cpp"))
    $fontesSistema = @(Get-ChildItem $src -Filter "*.cpp" | ForEach-Object { $_.FullName })

    Write-Host "== Compilacao =="
    $sistema = Join-Path $work "sistema.exe"
    Compilar "sistema" $fontesSistema $sistema $flags
    $testeDominio = Join-Path $work "teste_dominio.exe"
    $testeInterface = Join-Path $work "teste_interface.exe"
    $testePersistencia = Join-Path $work "teste_persistencia.exe"
    Compilar "teste_dominio" $fontesDominio $testeDominio $flags
    Compilar "teste_interface" $fontesInterface $testeInterface $flags
    Compilar "teste_persistencia" $fontesPersistencia $testePersistencia $flags

    Write-Host "== Testes diretos =="
    Rodar "testes diretos do dominio" $testeDominio
    Rodar "testes da interface" $testeInterface
    Rodar "testes de persistencia" $testePersistencia

    Write-Host "== Cenarios do menu =="
    $saida = ExecutarSistema (PrepararCenario "cenario1") (Join-Path $raiz "exemplos/cenario1.txt")
    ExigirTexto $saida "Personagem : Luna" "cenario1"
    ExigirTexto $saida "2000 / 20000" "cenario1"
    ExigirTexto $saida "Dados salvos." "cenario1"
    Write-Host "OK: cenario1"

    $saida = ExecutarSistema (PrepararCenario "desempates") (Join-Path $raiz "exemplos/desempates.txt")
    ExigirTexto $saida "Item de mesmo nome com categoria ou peso diferente" "desempates"
    ExigirTexto $saida "Limite de peso excedido" "desempates"
    ExigirTexto $saida "Peso deve ser maior que zero" "desempates"
    ExigirTexto $saida "0 / 20000" "desempates"
    Write-Host "OK: desempates"

    $saida = ExecutarSistema (PrepararCenario "limites") (Join-Path $raiz "exemplos/limites.txt")
    ExigirTexto $saida "Limite de peso excedido" "limites"
    ExigirTexto $saida "Quantidade maior que a disponivel no inventario" "limites"
    ExigirTexto $saida "Item inexistente" "limites"
    ExigirTexto $saida "0 / 20000" "limites"
    Write-Host "OK: limites"

    $saida = ExecutarSistema (PrepararCenario "entradas_invalidas") (Join-Path $raiz "exemplos/entradas_invalidas.txt")
    ExigirTexto $saida "Digite um numero inteiro valido." "entradas_invalidas"
    ExigirTexto $saida "Quantidade maior que a disponivel no inventario" "entradas_invalidas"
    ExigirTexto $saida "Limite de peso excedido" "entradas_invalidas"
    ExigirTexto $saida "500 / 20000" "entradas_invalidas"
    Write-Host "OK: entradas_invalidas"

    $saida = ExecutarSistema (PrepararCenario "sem_arquivo") (Join-Path $raiz "exemplos/sem_arquivo.txt")
    ExigirTexto $saida "Personagem : Aventureiro" "sem_arquivo"
    ExigirTexto $saida "0 / 20000" "sem_arquivo"
    Write-Host "OK: sem_arquivo"

    $saida = ExecutarSistema (PrepararCenario "separador") (Join-Path $raiz "exemplos/separador.txt")
    ExigirTexto $saida "Nome nao pode conter ponto e virgula ou quebra de linha" "separador"
    ExigirTexto $saida "Categoria nao pode conter ponto e virgula ou quebra de linha" "separador"
    ExigirTexto $saida "0 / 20000" "separador"
    Write-Host "OK: separador"

    Write-Host "== Persistencia, backup e recuperacao =="
    $persistencia = PrepararCenario "persistencia"
    $saida = ExecutarSistema $persistencia (Join-Path $raiz "exemplos/persistencia_criar.txt")
    ExigirTexto $saida "2000 / 20000" "persistencia criar"
    $dados = Join-Path $persistencia "dados.txt"
    $backup = Join-Path $persistencia "dados.txt.bak"
    Exigir (Test-Path $dados) "persistencia criar: dados.txt nao foi criado"
    $hashInicial = (Get-FileHash $dados -Algorithm SHA256).Hash

    $saida = ExecutarSistema $persistencia (Join-Path $raiz "exemplos/persistencia_carregar.txt")
    ExigirTexto $saida "2000 / 20000" "persistencia carregar"
    Exigir (Test-Path $backup) "persistencia carregar: backup nao foi criado"
    Exigir ((Get-FileHash $backup -Algorithm SHA256).Hash -eq $hashInicial) "persistencia: backup diferente da versao anterior"

    Remove-Item $dados
    $saida = ExecutarSistema $persistencia (Join-Path $raiz "exemplos/sem_arquivo.txt")
    ExigirTexto $saida "Personagem : Luna" "recuperacao"
    ExigirTexto $saida "2000 / 20000" "recuperacao"
    Exigir (Test-Path $dados) "recuperacao: dados.txt nao foi restaurado"
    Write-Host "OK: backup e recuperacao"

    TestarArquivoCorrompido "arquivo_invalido" "Numero invalido no arquivo"
    TestarArquivoCorrompido "arquivo_duplicado" "Item duplicado no arquivo"

    $dirCrlf = PrepararCenario "arquivo_crlf"
    $dadosCrlf = Join-Path $dirCrlf "dados.txt"
    Copy-Item (Join-Path $raiz "exemplos/arquivo_crlf.txt") $dadosCrlf
    $hashCrlf = (Get-FileHash $dadosCrlf -Algorithm SHA256).Hash
    $saida = ExecutarSistema $dirCrlf (Join-Path $raiz "exemplos/sem_arquivo.txt")
    ExigirTexto $saida "Personagem : Luna" "arquivo_crlf"
    ExigirTexto $saida "500 / 20000" "arquivo_crlf"
    Exigir (Test-Path (Join-Path $dirCrlf "dados.txt.bak")) "arquivo_crlf: backup nao foi criado"
    Exigir ((Get-FileHash (Join-Path $dirCrlf "dados.txt.bak") -Algorithm SHA256).Hash -eq $hashCrlf) "arquivo_crlf: backup nao preservou o original"
    Write-Host "OK: arquivo_crlf"

    Write-Host "== Sanitizadores =="
    $probe = Join-Path $work "san_probe.cpp"
    $probeExe = Join-Path $work "san_probe.exe"
    Set-Content -Path $probe -Value "int main() { return 0; }" -Encoding ascii
    $politicaAnterior = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    & $Compilador "-std=c++11" "-fsanitize=address,undefined" $probe "-o" $probeExe *> $null
    $sanitizadorDisponivel = ($LASTEXITCODE -eq 0)
    $ErrorActionPreference = $politicaAnterior
    if (-not $sanitizadorDisponivel) {
        Write-Host "Sanitizadores indisponiveis neste compilador (falha de compilacao ou link)."
    } else {
        $flagsSan = $flags + @("-fsanitize=address,undefined", "-fno-omit-frame-pointer")
        $sanDir = Join-Path $work "sanitizado"
        New-Item -ItemType Directory -Force $sanDir | Out-Null
        Compilar "teste_dominio (sanitizadores)" $fontesDominio (Join-Path $sanDir "teste_dominio.exe") $flagsSan
        Compilar "teste_interface (sanitizadores)" $fontesInterface (Join-Path $sanDir "teste_interface.exe") $flagsSan
        Compilar "teste_persistencia (sanitizadores)" $fontesPersistencia (Join-Path $sanDir "teste_persistencia.exe") $flagsSan
        Rodar "dominio com sanitizadores" (Join-Path $sanDir "teste_dominio.exe") $sanDir
        Rodar "interface com sanitizadores" (Join-Path $sanDir "teste_interface.exe") $sanDir
        Rodar "persistencia com sanitizadores" (Join-Path $sanDir "teste_persistencia.exe") $sanDir
    }

    Write-Host "RESULTADO: todos os testes passaram"
} catch {
    Write-Host ("FALHA: " + $_.Exception.Message) -ForegroundColor Red
    exit 1
} finally {
    Set-Location $localOriginal
    if (Test-Path $work) { Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue }
}

exit 0
