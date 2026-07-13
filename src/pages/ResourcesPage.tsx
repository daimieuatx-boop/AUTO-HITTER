import { useMemo, useState } from "react";
import { PageHeader } from "../components/PageHeader";
import { resourceFilters, resources } from "../data/sample";

export function ResourcesPage() {
  const [filter, setFilter] = useState<(typeof resourceFilters)[number]>("Tất cả");
  const [query, setQuery] = useState("");

  const filtered = useMemo(() => {
    return resources.filter((item) => {
      const matchType = filter === "Tất cả" || item.type === filter;
      const q = query.trim().toLowerCase();
      const matchQuery = !q || item.name.toLowerCase().includes(q);
      return matchType && matchQuery;
    });
  }, [filter, query]);

  return (
    <div className="inner-page">
      <PageHeader
        title="Tài nguyên"
        description="Tải về texture, script, model và các tài nguyên cho GTA V FiveM (mẫu)."
      />

      <p className="resource-count">Tổng cộng {filtered.length} tài nguyên.</p>

      <div className="resource-toolbar">
        <div className="filter-row">
          {resourceFilters.map((item) => (
            <button
              key={item}
              type="button"
              className={`chip ${filter === item ? "active" : ""}`}
              onClick={() => setFilter(item)}
            >
              {item}
            </button>
          ))}
        </div>
        <input
          type="search"
          className="search-input"
          placeholder="Tìm tài nguyên..."
          value={query}
          onChange={(e) => setQuery(e.target.value)}
        />
      </div>

      <ul className="resource-grid">
        {filtered.map((item) => (
          <li key={item.id}>
            <article className="resource-item">
              <span className="tag">{item.type}</span>
              <h2>{item.name}</h2>
              <p>
                {item.size} · {item.downloads.toLocaleString("vi-VN")} lượt tải
              </p>
              <button type="button" className="btn btn-ghost small">
                Tải xuống
              </button>
            </article>
          </li>
        ))}
      </ul>
    </div>
  );
}
