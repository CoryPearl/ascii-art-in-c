rm -rf frames
mkdir frames
ffmpeg -i $1 -vf "scale=100:-1" frames/frame_%04d.png