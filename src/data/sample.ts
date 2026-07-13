export const siteConfig = {
  brand: "NOVA CITY",
  brandSub: "ROLEPLAY",
  year: 2026,
  tagline: "Server GTA 5 Roleplay Việt Nam — FiveM",
  discordUrl: "https://discord.gg/example",
  connectUrl: "fivem://connect/play.novacity.example",
  serverIp: "play.novacity.example",
  status: "online" as const,
  players: { online: 128, max: 256 },
  visits: 18420,
  registrations: 3621,
};

export const navLinks = [
  { path: "/tin-tuc", label: "Tin Tức" },
  { path: "/su-kien", label: "Sự Kiện" },
  { path: "/huong-dan", label: "Hướng Dẫn" },
  { path: "/noi-quy", label: "Nội Quy" },
  { path: "/tai-nguyen", label: "Tài Nguyên" },
] as const;

export const newsItems = [
  {
    id: 1,
    title: "Cập nhật mùa hè 2026 — bản đồ mở rộng khu Downtown",
    date: "2026-07-10",
    category: "Cập Nhật",
    excerpt:
      "Khu Downtown được xây thêm 12 công trình mới, hệ thống kinh tế và việc làm được tinh chỉnh.",
  },
  {
    id: 2,
    title: "Mở đăng ký whitelist đợt tháng 7",
    date: "2026-07-05",
    category: "Thông Báo",
    excerpt:
      "Form whitelist mở đến hết ngày 20/07. Vui lòng đọc nội quy trước khi nộp đơn.",
  },
  {
    id: 3,
    title: "Phát hành bản vá anti-cheat v3.2",
    date: "2026-06-28",
    category: "Bảo Mật",
    excerpt:
      "Bản vá giảm false-positive và cải thiện log kiểm soát hành vi bất thường trong thành phố.",
  },
];

export const events = [
  {
    id: 1,
    title: "Cuộc đua đêm Nova Circuit",
    date: "2026-07-18 21:00",
    type: "Thường niên",
    location: "Sandy Shores · Pista #2",
    description: "Giải đua 5 vòng, giải thưởng tiền mặt in-game và xe độc quyền tuần.",
  },
  {
    id: 2,
    title: "Storyline: Shadow Harbor",
    date: "2026-07-25 20:00",
    type: "Storyline",
    location: "Cảng · Toàn thành phố",
    description: "Chuỗi sự kiện nội dung 3 tuần — băng đảng, cảnh sát và dân thường cùng tham gia.",
  },
  {
    id: 3,
    title: "Ngày hội nghề nghiệp",
    date: "2026-08-02 19:30",
    type: "Cộng đồng",
    location: "City Hall",
    description: "Tuyển dụng EMS, Mechanics, News và các job dân sự mới.",
  },
];

export const guides = [
  {
    id: 1,
    title: "Cài đặt FiveM & kết nối server",
    level: "Cơ bản",
    steps: [
      "Tải FiveM từ trang chính thức",
      "Mở FiveM, dán IP hoặc bấm Connect trên website",
      "Chọn nhân vật / tạo nhân vật mới",
    ],
  },
  {
    id: 2,
    title: "Nhập vai (IC) vs Ngoài vai (OOC)",
    level: "Cơ bản",
    steps: [
      "Trong thành phố chỉ nói chuyện theo nhân vật",
      "Dùng /ooc hoặc Discord cho thảo luận ngoài vai",
      "Không metagaming / powergaming",
    ],
  },
  {
    id: 3,
    title: "Quy trình xin việc & kinh tế",
    level: "Trung cấp",
    steps: [
      "Đến City Hall nhận giấy tờ cơ bản",
      "Ứng tuyển job trên app điện thoại in-game",
      "Thuế và hóa đơn tự trừ mỗi giờ online",
    ],
  },
];

export const rules = [
  {
    id: 1,
    group: "Quy chuẩn cộng đồng (OOC)",
    items: [
      "Tôn trọng staff và người chơi khác",
      "Không quấy rối, phân biệt đối xử, spam",
      "Không quảng cáo server khác trên Discord/chat",
    ],
  },
  {
    id: 2,
    group: "Quy chuẩn nhập vai (IC)",
    items: [
      "Giữ tính nhất quán của nhân vật",
      "FearRP bắt buộc trong tình huống bị đe dọa hợp lý",
      "Không RDM / VDM / NLR vi phạm",
    ],
  },
  {
    id: 3,
    group: "Kỹ thuật & tài khoản",
    items: [
      "Một người một tài khoản whitelist",
      "Cấm cheat, inject, exploit map/script",
      "Báo lỗi qua ticket Discord, không abuse bug",
    ],
  },
];

export const resources = [
  {
    id: 1,
    name: "Loading Screen Nova",
    type: "Script",
    size: "12 MB",
    downloads: 842,
  },
  {
    id: 2,
    name: "Pack biển số Việt Nam",
    type: "Texture",
    size: "4.2 MB",
    downloads: 1205,
  },
  {
    id: 3,
    name: "Vehicle handling dân sự v2",
    type: "Model",
    size: "38 MB",
    downloads: 563,
  },
  {
    id: 4,
    name: "SFX radio đồn cảnh sát",
    type: "Sound",
    size: "8.1 MB",
    downloads: 291,
  },
  {
    id: 5,
    name: "Map phụ kiện quán cà phê",
    type: "Map",
    size: "22 MB",
    downloads: 417,
  },
  {
    id: 6,
    name: "HUD tối giản Nova UI",
    type: "Pack",
    size: "6.7 MB",
    downloads: 978,
  },
];

export const resourceFilters = [
  "Tất cả",
  "Texture",
  "Script",
  "Model",
  "Sound",
  "Map",
  "Pack",
  "Khác",
] as const;

export const featuredStats = [
  { key: "FEATURE", value: "Economy v4" },
  { key: "SYSTEM", value: "Custom Jobs" },
  { key: "CORE", value: "Voice + Phone" },
] as const;
