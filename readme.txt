-------------------------------		OYNANIŞ		-----------------------------------
	ZİPLA   [SPACE]

	DURDUR	[P]

	TEKRAR	[R]

	ÇIKIŞ	[ESC]
	
1-) Özgür EKİZOĞLU - Yiğit SABANCI



2-) Seçilen Oyun Fikri

Oyun fikri olarak flappy bird mekanikleriyle aynı mantığa sahip bir fikir geliştridik. Oyunun temel hikayesi martının 10 canı ile kartallara çarpmadan, aşağıya düşmeden ve yukarıya çarpmadan simitleri toplayarak maksimum skoru elde etmesine dayanır. Aynı zamanda martı ile gizemli kutular alınır ve bu gizemli kutu martının oyun içerisinde farklı modlara geçmesine, ekrandaki engellerin temizlenmesine veya 10 saniyeliğine 2x puan toplamaya sebep olur. Farklı modlarda farklı mekanikler, görseller ve müzikler kullanılmıştır.







3-) Oyunu Derleme ve Çalıştırma

3.1-) EDS sistemi üzerinden yüklenmiş “oyun” klasörü içindeki “raylibdokusu” klasörünün  yolu (path), kodda 11. satırda bulunan #define DOSYA_YOLU  " …/ “ kısmındaki  “…”  yerine yapıştırılmalıdır. (path “ / ” ile başlayıp “ / ”  ile bitmelidir).

3.2-) “raylibdokusu” adlı klasör içerisinde oyunda kullanılan ses ve görüntü dosyaları bulunuduğu için bu klasör uygun adreste olmadan oyun tam anlamıyla çalışmayacaktır. 

3.3-) ÖRNEK:
#define DOSYA_YOLU "/Users/kullaniciadi/Desktop/oyun/raylibdokusu/"











4-) Sıralama Algoritması

Yüksek skorları sıralamak için bubble sort algoritması ve .txt dosyası kullandık. Her satırda önce kullanıcı adı ardından boşluk ardından skor olacak şekilde bir düzen oluşturduk.


5-)Pointer Kullanimi

5.1-) Dosya İşlemleri

-  Dosya okuma sırasında kullanılan işaretçinin kullanım nedeni konum takibidir. Eğer böyle olmasaydı döngü her başladığında “fscanf” dosyayi en baştan okumaya başlardı.
- Stack overflow hatasını önlemek için maksimum girdi 8 harf ile sınırlandırılmıştır.
- Oyun bittiginde veya oyuncu rekor kırdığında “SkorlariKaydet” fonksiyonu çağırılır ve hafızadaki veriyi “highscore.txt” dosyasina yazar. Bu işlem öncesi bir sıralama fonksiyonu (bubble sort) çağırılır ki skor tablosu istenilen sonucu versin.

5.2-) Karakter Dizileri
		- “const char* isim” işaretçi kullanımı nedeni fonksiyona tüm diziyi kopyalamak yerine metnin bellekte başladığı adresi göndermektir. 			- “const” kullanimi ile salt okunurluk hedeflenmiştir.
	
5.3-) Fonksiyon Parametrelerinde Yapıyı ve Değişkeni Güncelleme
-  “OyunuSifirla” fonksiyonu altında referans ile geçiş olarak adlandırdığımız türden işaretçiler kullanılmıştır. Sebebi ise “Oyuncu” yapısı içindeki parametrelere doğrudan erişim ve değer değişimidir.
	

5.4-)Yapı Elemanlarına Erişim
-  “OyunuSifirla” fonksiyonu içinde Oyuncu yapısı elemanlarına erişmek ve onları değiştirirken kullanılmıştır. Örneğin: o->pozisyon = (Vector2){100. 225 }; veya o->can = 10; gibi.







6-) Görev Paylaşımı

Kodlamaya başlamadan önce birlikte oyunun hikayesini düşündük ve hangi özellikleri ekleyip hangi özellikleri ekleyemeyeceğimizi planladık. Ardından önce basit mekanikler ve çizimler ile oyunun temel iskeletini oluşturduk. Oyun oynanılabilir hale geldikten sonra birimiz oyunun müzik ve ses efektleri kısmında yoğunlaştı, birimiz de oyunun görsel kısmı üzerinde yoğunlaştı. Görsel ve ses dizaynı da bitirince birlikte global değişkenler gibi genel optimizasyonlar yaptık.
