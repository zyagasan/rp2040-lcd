# RP2040 LCD 1.28 GIF Player

Waveshare RP2040-LCD-1.28 で GIF を再生するプロジェクト。

## ビルド
\`\`\`bash
pio run -t upload
\`\`\`

## GIF差し替え
\`\`\`bash
ffmpeg -i input.gif -vf "scale=w=240:h=240:force_original_aspect_ratio=increase,crop=240:240,fps=20" -gifflags -transdiff -loop 0 -y movie.gif
gifsicle -O3 --colors 64 movie.gif -o movie_opt.gif
xxd -i movie_opt.gif | sed '1s/^/const /' | sed 's/^unsigned int/const unsigned int/' > src/gif_data.h
\`\`\`
