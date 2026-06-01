#  Mini Unix Shell in C

Bu proje, C dili kullanılarak geliştirilmiş, Unix/Linux işletim sistemlerinin temel süreç yönetimi (process management) ve IPC (Inter-Process Communication) mekanizmalarını uygulayan özel bir komut satırı kabuğudur (shell). 

Marmara Üniversitesi Sistem Programlama dersi kapsamında geliştirilmiş olup, işletim sistemlerinin arka planda süreçleri nasıl izole ettiğini, boru hatlarını (pipes) nasıl kurduğunu ve donanım kaynaklarını nasıl optimize ettiğini (zombie process önleme) göstermeyi amaçlamaktadır.

## Öne Çıkan Özellikler

- **Gömülü (Built-in) Komutlar:** `cd`, `exit` ve `history` (son 10 komutu listeleme) gibi temel kabuk komutlarının doğrudan ana süreç içinde işlenmesi.
- **Boru Hattı (Pipe `|`) Desteği:** İki farklı süreç arasında tek yönlü veri köprüsü kurularak, birinci komutun standart çıktısının (STDOUT) ikinci komutun standart girdisine (STDIN) bağlanması (Örn: `ls -l | grep txt`).
- **Arka Plan Süreç Yönetimi (Background `&`):** Uzun süren işlemlerin ana kabuğu kilitlemesini önlemek için arka planda çalıştırılması (Örn: `sleep 5 &`).
- **Zombi Proses (Zombie Process) Temizliği:** Arka planda işi biten süreçlerin sistemde kaynak tüketmesini engellemek için `waitpid` ve `WNOHANG` kullanılarak kalıntıların otomatik temizlenmesi.
- **Hata Yönetimi (Robustness):** Hatalı komut girişlerinde ana shell'in çökmesini engelleyen güvenli yürütme yapısı.

## Kullanılan Sistem Çağrıları (System Calls)

Projenin çekirdek mimarisinde aşağıdaki POSIX sistem çağrıları aktif olarak kullanılmıştır:
- `fork()`, `execvp()`, `waitpid()`
- `pipe()`, `dup2()`
- `chdir()`, `getcwd()`

## Geliştirici

Ahmet Gemici
Öğrenci No: 170423041
Marmara Üniversitesi - Bilgisayar Mühendisliği

