// Linux x86-64, Rust std + libc ABI only. No external crates.
// Minimal Wayland v1 pointer-driven UI; no keyboard/IME or decorations.
#[allow(dead_code)] mod mini_ui;
use mini_ui::{App, Event, W, H};
use std::{env, fs::File, io::{self, Read, Write},
    os::{fd::{AsRawFd, FromRawFd, RawFd}, unix::net::UnixStream},
    path::PathBuf, ffi::c_void};
// ABI layouts for Linux x86-64/glibc. Do not port by copying these blindly.
#[repr(C)] struct Iovec { base:*mut c_void, len:usize }
#[repr(C)] struct Msghdr { name:*mut c_void, namelen:u32,
    iov:*mut Iovec, iovlen:usize, control:*mut c_void,
    controllen:usize, flags:i32 }
#[repr(C)] struct Cmsghdr { len:usize, level:i32, kind:i32 }
#[repr(C)] struct Control { header:Cmsghdr, fd:i32, pad:i32 }
extern "C" {
    fn memfd_create(name:*const i8, flags:u32)->i32;
    fn sendmsg(fd:i32, msg:*const Msghdr, flags:i32)->isize;
}
fn error(msg:&str)->io::Error {io::Error::new(io::ErrorKind::InvalidData,msg)}
fn message(id:u32, op:u32, args:&[u32])->Vec<u8> {
    let mut b=Vec::new();
    for x in [id,(((8+args.len()*4) as u32)<<16)|op] {b.extend(x.to_ne_bytes());}
    for &x in args {b.extend(x.to_ne_bytes());} b
}
fn request(s:&mut UnixStream,id:u32,op:u32,args:&[u32])->io::Result<()> {
    s.write_all(&message(id,op,args))
}
fn with_fd(s:&mut UnixStream,id:u32,op:u32,args:&[u32],fd:RawFd)->io::Result<()> {
    let mut b=message(id,op,args);
    let mut iov=Iovec{base:b.as_mut_ptr().cast(),len:b.len()};
    // CMSG_LEN(4)=20, CMSG_SPACE(4)=24 on this ABI.
    let mut c=Control{header:Cmsghdr{len:20,level:1,kind:1},fd,pad:0};
    let m=Msghdr{name:std::ptr::null_mut(),namelen:0,iov:&mut iov,iovlen:1,
        control:(&mut c as *mut Control).cast(),controllen:24,flags:0};
    let n=loop {let n=unsafe{sendmsg(s.as_raw_fd(),&m,0x4000)}; // MSG_NOSIGNAL
        if n>=0 {break n as usize;}
        let e=io::Error::last_os_error();if e.kind()!=io::ErrorKind::Interrupted{return Err(e);}
    };
    if n==0{return Err(error("sendmsg zero"));} s.write_all(&b[n..])
}
fn words(b:&[u8])->Vec<u32>{b.chunks_exact(4).map(|x|u32::from_ne_bytes(x.try_into().unwrap())).collect()}
fn read_msg(s:&mut UnixStream)->io::Result<(u32,u32,Vec<u8>)>{
    let mut h=[0u8;8];s.read_exact(&mut h)?;let h=words(&h);
    let size=(h[1]>>16) as usize;if size<8||size%4!=0{return Err(error("invalid size"));}
    let mut b=vec![0;size-8];s.read_exact(&mut b)?;Ok((h[0],h[1]&65535,b))
}
fn bind(s:&mut UnixStream,name:u32,iface:&str,id:u32)->io::Result<()> {
    let mut bytes=iface.as_bytes().to_vec();bytes.push(0);let n=bytes.len();
    while bytes.len()%4!=0{bytes.push(0);}
    let mut a=vec![name,n as u32];a.extend(words(&bytes));a.extend([1,id]);request(s,2,0,&a)
}
fn draw(s:&mut UnixStream, app:&App, w:usize,h:usize,next:&mut u32)->io::Result<()> {
    if w==0||h==0||w>4096||h>4096{return Err(error("unsupported size"));}
    let stride=w*4;let size=stride*h;let src=app.render();
    let mut pixels=Vec::with_capacity(size);
    for y in 0..h {for x in 0..w {let p=src[(y*H/h)*W+x*W/w]|0xff000000;
        pixels.extend(p.to_ne_bytes());}}
    let fd=unsafe{memfd_create(b"rust-ui\0".as_ptr().cast(),1)};
    if fd<0{return Err(io::Error::last_os_error());}
    let mut file=unsafe{File::from_raw_fd(fd)}; // File owns the FD
    file.set_len(size as u64)?;file.write_all(&pixels)?;
    let pool=*next;let buf=pool+1;*next=(*next).checked_add(2).ok_or_else(||error("ID overflow"))?;
    with_fd(s,5,0,&[pool,size as u32],file.as_raw_fd())?;
    request(s,pool,0,&[buf,0,w as u32,h as u32,stride as u32,1])?;
    request(s,pool,1,&[])?;request(s,7,1,&[buf,0,0])?;
    request(s,7,2,&[0,0,w as u32,h as u32])?;request(s,7,6,&[])?;
    // Immutable buffer, never reused; compositor owns its reference.
    request(s,buf,0,&[])
}
fn main()->io::Result<()> {
    let d=env::var("WAYLAND_DISPLAY").unwrap_or("wayland-0".into());
    let path=if d.starts_with('/') {PathBuf::from(d)} else {PathBuf::from(env::var_os("XDG_RUNTIME_DIR").ok_or_else(||error("runtime dir"))?).join(d)};
    let mut s=UnixStream::connect(path)?;
    request(&mut s,1,1,&[2])?;request(&mut s,1,0,&[3])?;
    let mut globals=[None;4];
    loop {let (id,op,b)=read_msg(&mut s)?;
        if id==1&&op==0{return Err(error("display error"));} if id==3&&op==0{break;}
        if id==2&&op==0&&b.len()>=12 {let a=words(&b);let n=a[1] as usize;
            if n>0&&8+n<=b.len()&&b[8+n-1]==0 {
                let key=match &b[8..8+n-1] {b"wl_compositor"=>Some(0),b"wl_shm"=>Some(1),b"xdg_wm_base"=>Some(2),b"wl_seat"=>Some(3),_=>None};
                if let Some(k)=key{globals[k]=Some(a[0]);}
            }
        }
    }
    for (i,(iface,id)) in [("wl_compositor",4),("wl_shm",5),("xdg_wm_base",6),("wl_seat",10)].into_iter().enumerate(){
        bind(&mut s,globals[i].ok_or_else(||error("missing global"))?,iface,id)?;
    }
    request(&mut s,4,0,&[7])?;request(&mut s,6,2,&[8,7])?;request(&mut s,8,1,&[9])?;
    request(&mut s,9,7,&[W as u32,H as u32])?;request(&mut s,9,8,&[W as u32,H as u32])?;
    request(&mut s,7,6,&[])?;
    let mut app=App::new();let mut next=12;let(mut w,mut h)=(W,H);
    let(mut ready,mut pointer)=(false,false);let(mut x,mut y)=(0,0);
    loop {let(id,op,b)=read_msg(&mut s)?;let a=words(&b);let mut redraw=false;
        match (id,op) {
            (1,0)=>return Err(error("display error")),
            (6,0) if !a.is_empty()=>request(&mut s,6,3,&[a[0]])?,
            (9,0) if a.len()>=2=>{if (a[0] as i32)>0{w=a[0] as usize;} if (a[1] as i32)>0{h=a[1] as usize;}},
            (9,1)=>break,
            (8,0) if !a.is_empty()=>{request(&mut s,8,4,&[a[0]])?;ready=true;redraw=true;},
            (10,0) if !a.is_empty() && a[0]&1!=0 && !pointer=>{request(&mut s,10,0,&[11])?;pointer=true;},
            (10,0) if !a.is_empty() && a[0]&1==0=>{app.event(Event::Cancel);redraw=true;},
            (11,0) if a.len()>=4=>{x=(a[2] as i32 as f64/256.0*W as f64/w as f64) as i32;y=(a[3] as i32 as f64/256.0*H as f64/h as f64) as i32;app.event(Event::Move(x,y));redraw=true;},
            (11,1)=>{app.event(Event::Cancel);redraw=true;},
            (11,2) if a.len()>=3=>{x=(a[1] as i32 as f64/256.0*W as f64/w as f64) as i32;y=(a[2] as i32 as f64/256.0*H as f64/h as f64) as i32;app.event(Event::Move(x,y));redraw=true;},
            (11,3) if a.len()>=4&&a[2]==0x110=>{app.event(if a[3]==1{Event::Down(x,y)}else{Event::Up(x,y)});redraw=true;},
            _=>{}
        }
        if ready&&redraw {draw(&mut s,&app,w,h,&mut next)?;}
    }
    // Socket drop releases all server resources. Minimal lab, not a full client.
    Ok(())
}
