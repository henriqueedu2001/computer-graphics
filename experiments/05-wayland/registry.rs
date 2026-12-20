// Wayland wire protocol; no external crates, no incoming FD messages bound.
use std::{env,io::{self,Read,Write},os::unix::net::UnixStream,path::PathBuf};
fn main()->io::Result<()> {
    let display=env::var("WAYLAND_DISPLAY").unwrap_or("wayland-0".into());
    let path=if display.starts_with('/') {PathBuf::from(display)} else {
        PathBuf::from(env::var_os("XDG_RUNTIME_DIR").ok_or_else(||io::Error::other("XDG_RUNTIME_DIR missing"))?).join(display)
    };
    let mut s=UnixStream::connect(path)?;
    for (opcode,id) in [(1u32,2u32),(0,3)] {
        for n in [1u32,(12<<16)|opcode,id] {s.write_all(&n.to_ne_bytes())?;}
    }
    loop {
        let mut h=[0u8;8];s.read_exact(&mut h)?;
        let obj=u32::from_ne_bytes(h[..4].try_into().unwrap());
        let word=u32::from_ne_bytes(h[4..].try_into().unwrap());
        let size=(word>>16) as usize;let op=word&65535;
        if size<8||size%4!=0 {return Err(io::Error::other("bad frame"));}
        let mut b=vec![0;size-8];s.read_exact(&mut b)?;
        if obj==1&&op==0 {return Err(io::Error::other("display error"));}
        if obj==3&&op==0 {break;}
        if obj==2&&op==0&&b.len()>=12 {
            let u=|i| u32::from_ne_bytes(b[i..i+4].try_into().unwrap());
            let n=u(4) as usize;let padded=(n+3)&!3;
            if n>0&&8+padded+4<=b.len()&&b[8+n-1]==0 {
                println!("{} {} v{}",u(0),String::from_utf8_lossy(&b[8..8+n-1]),u(8+padded));
            }
        }
    }Ok(())
}
