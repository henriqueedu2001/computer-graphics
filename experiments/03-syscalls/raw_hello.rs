// Linux x86-64, no libc, no std; ABI-specific.
#![no_std]
#![no_main]
use core::{arch::asm,panic::PanicInfo};
#[panic_handler] fn panic(_: &PanicInfo)->! {exit(1)}
fn exit(n:usize)->! {unsafe {asm!("syscall",in("rax") 60usize,in("rdi") n,options(noreturn))}}
#[no_mangle] pub extern "C" fn _start()->! {
    let msg=b"Hello from syscall\n";
    unsafe {asm!("syscall",inlateout("rax") 1usize=>_,in("rdi") 1usize,
       in("rsi") msg.as_ptr(),in("rdx") msg.len(),lateout("rcx") _,lateout("r11") _);}
    exit(0)
}
