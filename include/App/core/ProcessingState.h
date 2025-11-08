#pragma once
#include <QObject>
#include <QString>
#include <QVector>
#include <memory>
#include <functional>


enum class ProcNodeType { Source, Filter, Derived };


class ProcNode : public QObject {
	Q_OBJECT
public:
	ProcNode(QString name, ProcNodeType t, QObject* parent = nullptr)
		: QObject(parent), name_(std::move(name)), type_(t) {}


	const QString& name() const { return name_; }
	ProcNodeType type() const { return type_; }
	bool enabled() const { return enabled_; }
	void setEnabled(bool en) { if (enabled_ != en) { enabled_ = en; emit nodeChanged(); } }


	void addChild(std::shared_ptr<ProcNode> n) { children_.push_back(std::move(n)); emit nodeChanged(); }
	const QVector<std::shared_ptr<ProcNode>>& children() const { return children_; }


signals:
	void nodeChanged();


private:
	QString name_;
	ProcNodeType type_{ ProcNodeType::Source };
	bool enabled_{ true };
	QVector<std::shared_ptr<ProcNode>> children_;
};


class ProcessingGraph : public QObject {
	Q_OBJECT
public:
	explicit ProcessingGraph(QObject* parent = nullptr);


	std::shared_ptr<ProcNode> addSource(const QString& name);
	std::shared_ptr<ProcNode> addFilter(std::shared_ptr<ProcNode> parent, const QString& name);
	std::shared_ptr<ProcNode> addDerived(std::shared_ptr<ProcNode> parent, const QString& name);


	const QVector<std::shared_ptr<ProcNode>>& roots() const { return roots_; }


signals:
	void graphChanged();


private:
	QVector<std::shared_ptr<ProcNode>> roots_;
};