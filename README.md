# Angry Birds Epic para PS Vita

Port não oficial, feito por fãs, do Angry Birds Epic (All Stars 1.2.8.1, Android) para a PS Vita. O código C# original do jogo (`libil2cpp.so`) corre diretamente na consola. O motor Unity foi substituído por um motor próprio em C++, escrito para este port: cenas, animação, partículas, som, interface e gráficos em GXM.

**Este repositório não contém o jogo.** Precisas do teu próprio APK.

## Instalar

1. Instala o plugin [kubridge](https://github.com/bythos14/kubridge) 0.3.1: copia `kubridge.skprx` para `ur0:tai/` e junta `ur0:tai/kubridge.skprx` por baixo de `*KERNEL` no `ur0:tai/config.txt`. Reinicia a consola.
2. Copia o teu APK do All Stars 1.2.8.1 para `ux0:data/epic/base.apk`.
3. Compila e instala o `epic.vpk` (ver abaixo).

O progresso fica em `ux0:data/epic/save` e o registo de erros em `ux0:data/epic/log.txt`.

## Compilar

Precisas do [VitaSDK](https://vitasdk.org), CMake, Ninja e Python com Pillow. As imagens do ícone e dos ecrãs são criadas a partir do teu APK. O `arte.py` usa a fonte Arial do Windows.

```
python arte.py caminho/para/base.apk
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Estado

Testado na consola: arranque, mapa e combates. Por testar: arena, eventos e as zonas mais avançadas do mapa. Os vídeos são saltados.

## Créditos

- [kubridge](https://github.com/bythos14/kubridge), usado para carregar o código do jogo
- [SDL](https://www.libsdl.org): shaders GXM em `src/sdl_gxm_shaders.h`, com licença zlib
- [VitaSDK](https://vitasdk.org)

Angry Birds e Angry Birds Epic são marcas da Rovio Entertainment. Este projeto não tem ligação à Rovio nem o seu apoio.
