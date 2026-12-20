// A dependency-free UI core. The CLI is a deterministic headless backend.
use std::{fs::File,io::{self,Write}};
pub const W:usize=480;pub const H:usize=280;
#[derive(Clone,Copy,Debug)] pub struct Rect {pub x:i32,pub y:i32,pub w:i32,pub h:i32}
impl Rect {fn hit(self,x:i32,y:i32)->bool{x>=self.x&&y>=self.y&&x<self.x+self.w&&y<self.y+self.h}}
#[derive(Clone,Copy)] pub enum Event {Move(i32,i32),Down(i32,i32),Up(i32,i32),Cancel}
#[derive(Clone,Copy)] enum Cmd {Fill(Rect,u32),Label(i32,i32,u32,u32)}
pub struct App {pub count:u32,hover:bool,pressed:bool}
const BUTTON:Rect=Rect{x:140,y:110,w:200,h:64};
impl App {
    pub fn new()->Self{Self{count:0,hover:false,pressed:false}}
    pub fn event(&mut self,e:Event){match e{
        Event::Move(x,y)=>self.hover=BUTTON.hit(x,y),
        Event::Down(x,y)=>{self.hover=BUTTON.hit(x,y);self.pressed=self.hover;},
        Event::Up(x,y)=>{self.hover=BUTTON.hit(x,y);if self.pressed&&self.hover{self.count=self.count.saturating_add(1);}self.pressed=false;},
        Event::Cancel=>{self.hover=false;self.pressed=false;}
    }}
    fn view(&self)->Vec<Cmd>{vec![
        Cmd::Fill(Rect{x:30,y:30,w:420,h:220},0xf1f5f9),
        Cmd::Fill(BUTTON,if self.pressed&&self.hover{0x1e40af}else if self.hover{0x3b82f6}else{0x2563eb}),
        Cmd::Label(200,130,self.count,0xffffff),
    ]}
    pub fn render(&self)->Vec<u32>{
        let mut b=vec![0x152238;W*H];
        for c in self.view(){match c{Cmd::Fill(r,color)=>fill(&mut b,r,color),Cmd::Label(x,y,n,color)=>{
            for (i,ch) in n.to_string().bytes().enumerate(){digit(&mut b,x+i as i32*16,y,ch-b'0',color);}
        }}}b
    }
}
fn fill(b:&mut [u32],r:Rect,c:u32){
    for y in r.y.max(0)..(r.y+r.h).min(H as i32){for x in r.x.max(0)..(r.x+r.w).min(W as i32){b[y as usize*W+x as usize]=c;}}
}
const DIGITS:[[u8;5];10]=[
    [7,5,5,5,7], [2,6,2,2,7], [7,1,7,4,7], [7,1,7,1,7],
    [5,5,7,1,1], [7,4,7,1,7], [7,4,7,5,7], [7,1,1,1,1],
    [7,5,7,5,7], [7,5,7,1,7],
];
fn digit(b:&mut[u32],x:i32,y:i32,n:u8,c:u32){
    for (j,row) in DIGITS[n as usize].iter().enumerate(){for i in 0..3{if row&(1<<(2-i))!=0{fill(b,Rect{x:x+i*4,y:y+j as i32*4,w:4,h:4},c)}}}
}
fn save(path:&str,b:&[u32])->io::Result<()> {
    let mut f=File::create(path)?;write!(f,"P6\n{W} {H}\n255\n")?;
    let rgb:Vec<u8>=b.iter().flat_map(|p|[(p>>16) as u8,(p>>8) as u8,*p as u8]).collect();f.write_all(&rgb)
}
fn main()->io::Result<()> {
    let mut a=App::new();save("before.ppm",&a.render())?;
    for _ in 0..3{a.event(Event::Down(180,140));a.event(Event::Up(180,140));}
    save("after.ppm",&a.render())?;println!("count={}",a.count);Ok(())
}
#[cfg(test)] mod tests {use super::*;
    #[test] fn click_inside(){let mut a=App::new();a.event(Event::Down(150,130));a.event(Event::Up(150,130));assert_eq!(a.count,1);}
    #[test] fn drag_out(){let mut a=App::new();a.event(Event::Down(150,130));a.event(Event::Up(0,0));assert_eq!(a.count,0);}
    #[test] fn edge(){assert!(!BUTTON.hit(340,130));}
    #[test] fn cancel(){let mut a=App::new();a.event(Event::Down(150,130));a.event(Event::Cancel);a.event(Event::Up(150,130));assert_eq!(a.count,0);}
}
