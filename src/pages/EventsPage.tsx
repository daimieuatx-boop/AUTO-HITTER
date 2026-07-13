import { PageHeader } from "../components/PageHeader";
import { events } from "../data/sample";

export function EventsPage() {
  return (
    <div className="inner-page">
      <PageHeader
        title="Sự kiện"
        description="Các sự kiện trong server — từ sự kiện thường niên đến storyline đặc biệt."
      />
      <ul className="content-list">
        {events.map((event) => (
          <li key={event.id} className="content-row">
            <div className="row-meta">
              <span className="tag">{event.type}</span>
              <time>{event.date}</time>
            </div>
            <h2>{event.title}</h2>
            <p className="subtle">{event.location}</p>
            <p>{event.description}</p>
          </li>
        ))}
      </ul>
    </div>
  );
}
