#include <App/core/ProcessingState.h>


ProcessingGraph::ProcessingGraph(QObject* parent) : QObject(parent) {}


std::shared_ptr<ProcNode> ProcessingGraph::addSource(const QString& name) {
	auto n = std::make_shared<ProcNode>(name, ProcNodeType::Source);
	roots_.push_back(n);
	emit graphChanged();
	return n;
}


std::shared_ptr<ProcNode> ProcessingGraph::addFilter(std::shared_ptr<ProcNode> parent, const QString& name) {
	auto n = std::make_shared<ProcNode>(name, ProcNodeType::Filter);
	parent->addChild(n);
	emit graphChanged();
	return n;
}


std::shared_ptr<ProcNode> ProcessingGraph::addDerived(std::shared_ptr<ProcNode> parent, const QString& name) {
	auto n = std::make_shared<ProcNode>(name, ProcNodeType::Derived);
	parent->addChild(n);
	emit graphChanged();
	return n;
}