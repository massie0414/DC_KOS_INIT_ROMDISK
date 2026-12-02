# DC_KOS_INIT_ROMDISK

Dreamcast 向け [KallistiOS (KOS)](https://github.com/KallistiOS/KallistiOS) の `KOS_INIT_ROMDISK` マクロの使い方を示す最小サンプルです。

`romdisk/` ディレクトリ以下のファイルを ROMFS イメージにまとめて ELF に埋め込み、起動時に `/rd` へ自動マウントします。プログラムからは `fopen` / `opendir` といった通常のファイル API でそのまま読み出せます。

## 動作内容

起動すると 640x480 の画面に次の内容を表示します（同じ内容を `printf` で dc-tool / シリアルにも出力します）。

1. `/rd` のファイル一覧
2. `/rd/hello.txt` の中身
3. `/rd/data/info.txt` の中身（サブディレクトリの例）

コントローラの START ボタンを押すと終了します。

## 必要な環境

- Windows
- [DreamSDK](https://www.dreamsdk.org/)（`C:\DreamSDK` にインストール済みであること）
- [Flycast](https://github.com/flyinghead/flycast)（`run.bat` を使う場合。`C:\flycast\flycast.exe` を想定）

インストール先が異なる場合は `build.bat` / `run.bat` 内のパスを書き換えてください。

## ビルドと実行

```powershell
.\build.bat
```

DreamSDK の bash 環境で `make` を実行し、`romdisk_sample.elf` を生成します。引数はそのまま `make` に渡されるので、`.\build.bat clean` でクリーンできます。

```powershell
.\run.bat
```

Flycast で ELF を直接起動します。ELF がまだ無ければ先にビルドします。

DreamSDK のシェルから直接ビルドする場合は `make` だけで構いません。

## ファイル構成

| パス | 内容 |
| --- | --- |
| `main.c` | サンプル本体。`KOS_INIT_ROMDISK(romdisk_data)` を指定し、`/rd` の内容を表示する |
| `Makefile` | `romdisk/` → `romdisk.img` → `romdisk.o` を生成して ELF にリンクする |
| `romdisk/` | ELF に埋め込まれるファイル群（`/rd` としてマウントされる） |
| `build.bat` | DreamSDK の bash 経由で `make` を実行する |
| `run.bat` | Flycast で ELF を起動する |

## 仕組み

### romdisk の生成

`Makefile` で次の 2 段階を行います。

1. `genromfs` で `romdisk/` 以下を `romdisk.img`（ROMFS イメージ）にまとめる
2. KOS 付属の `bin2c` で `romdisk.img` を C ソースに変換し、`romdisk.o` としてコンパイルする

これにより `romdisk_data`（イメージ本体）と `romdisk_size` というシンボルが定義されます。

### 自動マウント

```c
extern const unsigned char romdisk_data[];

KOS_INIT_FLAGS(INIT_DEFAULT);
KOS_INIT_ROMDISK(romdisk_data);
```

`KOS_INIT_ROMDISK` にイメージの先頭アドレスを渡すと、KOS の初期化時に `/rd` へマウントされます。`main()` の時点で `/rd/hello.txt` などがすぐに開けます。

### KOS 標準ルールを使わない理由

KOS の `Makefile.rules` にある `KOS_ROMDISK_DIR` の仕組みは `romdiskbase` を一緒にリンクし、`__kos_romdisk` を定義します。これは `KOS_INIT_ROMDISK` と同時には使えないため、このサンプルでは `genromfs` + `bin2c` で `romdisk.o` を自前で作っています。

## romdisk にファイルを追加する

`romdisk/` 以下にファイルやディレクトリを置いて再ビルドするだけです。`romdisk/foo/bar.txt` は実行時に `/rd/foo/bar.txt` として読めます。`Makefile` は `romdisk/` 以下の全ファイルを依存関係に含めているので、ファイルを変更すると自動で再生成されます。

なお romdisk は ELF に丸ごと埋め込まれてメモリに常駐するため、大きなデータを入れるとその分メモリを消費します。
