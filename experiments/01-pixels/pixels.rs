use std::{fs::File, io::{self, Write}};
const W: usize = 320;
const H: usize = 200;
fn pixel(buf: &mut [u8], x: usize, y: usize, rgb: [u8;3]) {
    if x < W && y < H {
        let i = 3*(y*W+x);
        buf[i..i+3].copy_from_slice(&rgb);
    }
}
fn main() -> io::Result<()> {
    let mut b = vec![0; W*H*3];
    for y in 0..H { for x in 0..W {
        pixel(&mut b,x,y,[20+(x*100/W) as u8,30+(y*90/H) as u8,90]);
    }}
    for y in 65..135 { for x in 80..240 {
        pixel(&mut b,x,y,[60,130,240]);
    }}
    let mut f = File::create("pixels-rust.ppm")?;
    write!(f,"P6\n{W} {H}\n255\n")?;
    f.write_all(&b)
}
