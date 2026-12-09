# Executa todos os testes da Unidade 2 em uma pasta temporaria.
# Uso: powershell -ExecutionPolicy Bypass -File testes\executar_testes.ps1
# Opcional: -Compilador "C:\msys64\ucrt64\bin\g++.exe"
param(
    [string]$Compilador = "g++"
)

$ErrorActionPreference = "Stop"
$raiz = Split-Path -Parent $PSScriptRoot
$flags = @("-std=c++11", "-Wall", "-Wextra", "-Werror")
$work = Join-Path ([System.IO.Path]::GetTempPath()) ("inventario_rpg_u2_testes_" + $PID)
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

function ExigirOrdem {
    param([string]$texto, [string]$primeiro, [string]$segundo, [string]$contexto)
    $posPrimeiro = $texto.IndexOf($primeiro)
    $posSegundo = $texto.IndexOf($segundo)
    if ($posPrimeiro -lt 0 -or $posSegundo -lt 0 -or $posPrimeiro -ge $posSegundo) {
        throw "$contexto`: esperava '$primeiro' antes de '$segundo'"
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
    Write-Host "OK: $nome"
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
        (Join-Path $src "Menu.cpp")
    )
    $fontesSistema = @(Get-ChildItem $src -Filter "*.cpp" | ForEach-Object { $_.FullName })

    Write-Host "== Compilacao =="
    $sistema = Join-Path $work "sistema.exe"
    Compilar "sistema" $fontesSistema $sistema $flags
    $testeDominio = Join-Path $work "teste_dominio.exe"
    $testeInterface = Join-Path $work "teste_interface.exe"
    Compilar "teste_dominio" $fontesDominio $testeDominio $flags
    Compilar "teste_interface" $fontesInterface $testeInterface $flags

    Write-Host "== Testes diretos =="
    Rodar "testes do dominio" $testeDominio
    Rodar "testes da interface" $testeInterface

    Write-Host "== Cenarios do menu =="
    $saida = ExecutarSistema (PrepararCenario "cenario1") (Join-Path $raiz "exemplos/cenario1.txt")
    ExigirTexto $saida "Personagem : Luna" "cenario1"
    ExigirTexto $saida "2000 / 20000" "cenario1"
    ExigirTexto $saida "ITENS (2)" "cenario1"
    ExigirTexto $saida "CATEGORIAS (2)" "cenario1"
    ExigirTexto $saida "Ate logo!" "cenario1"
    Write-Host "OK: cenario1"

    $saida = ExecutarSistema (PrepararCenario "limites") (Join-Path $raiz "exemplos/limites.txt")
    ExigirTexto $saida "Item coletado." "limites"
    ExigirTexto $saida "Erro: dados invalidos, item incompativel ou limite de peso." "limites"
    ExigirTexto $saida "Erro: item inexistente ou quantidade invalida." "limites"
    ExigirTexto $saida "Item retirado." "limites"
    ExigirTexto $saida "Inventario vazio." "limites"
    ExigirTexto $saida "0 / 20000" "limites"
    Write-Host "OK: limites"

    $saida = ExecutarSistema (PrepararCenario "desempates") (Join-Path $raiz "exemplos/desempates.txt")
    ExigirTexto $saida "Erro: dados invalidos, item incompativel ou limite de peso." "desempates"
    ExigirOrdem $saida "Alfa" "Zeta" "desempates"
    ExigirTexto $saida "0 / 20000" "desempates"
    Write-Host "OK: desempates"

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
        Rodar "dominio com sanitizadores" (Join-Path $sanDir "teste_dominio.exe") $sanDir
        Rodar "interface com sanitizadores" (Join-Path $sanDir "teste_interface.exe") $sanDir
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
