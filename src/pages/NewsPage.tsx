import { PageHeader } from "../components/PageHeader";
import { newsItems } from "../data/sample";

export function NewsPage() {
  return (
    <div className="inner-page">
      <PageHeader
        title="Tin tức"
        description="Cập nhật tin tức, thông tin mới nhất từ server Nova City Roleplay."
      />
      <ul className="content-list">
        {newsItems.map((item) => (
          <li key={item.id} className="content-row">
            <div className="row-meta">
              <span className="tag">{item.category}</span>
              <time dateTime={item.date}>{item.date}</time>
            </div>
            <h2>{item.title}</h2>
            <p>{item.excerpt}</p>
          </li>
        ))}
      </ul>
    </div>
  );
}
