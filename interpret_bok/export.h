#pragma once

#include <common/standard.h>
#include <common/net.h>

#include <parse_bok/expression.h>
#include <parse_bok/modfile.h>
#include <parse_bok/type_name.h>
#include <parse_bok/function_decl.h>
#include <parse_bok/function.h>

#include <bok/project.h>
#include <bok/program.h>

#include <arithmetic/expression.h>
#include <arithmetic/state.h>
#include <arithmetic/action.h>

#include <interpret_arithmetic/export.h>

namespace parse_bok {

string export_value(const arithmetic::Value &v);

struct ExpressionExporter : arithmetic::ExpressionExporter {
	ucs::ConstNetlist nets;

	ExpressionExporter(ucs::ConstNetlist nets);
	~ExpressionExporter();

	parse_expression::operation export_operator(int func) const override;
	const parse_expression::precedence_set &precedence() const override;
	parse_expression::expression::argument export_constant(arithmetic::Value value) const override;
	parse_expression::expression::argument export_literal(size_t index) const override;
};

parse_expression::expression export_expression(const arithmetic::Expression &expr, ucs::ConstNetlist nets);
parse_expression::assignment export_assignment(const arithmetic::Action &expr, ucs::ConstNetlist nets);

struct CompositionExporter : arithmetic::CompositionExporter {
	ucs::ConstNetlist nets;

	CompositionExporter(ucs::ConstNetlist nets);
	~CompositionExporter();

	parse_expression::operation export_operator(int func) const override;
	const parse_expression::precedence_set &precedence() const override;
	parse_expression::expression::argument export_action(const arithmetic::Action &expr) const override;
};

parse_expression::expression export_composition(const arithmetic::Parallel &expr, ucs::ConstNetlist nets);
parse_expression::expression export_composition(const arithmetic::Choice &expr, ucs::ConstNetlist nets);



parse_bok::function::declaration export_declaration(const bok::Program &prgm, const bok::Instance &inst);
parse_bok::function::type_name export_type_name(const bok::Program &prgm, bok::TypeId id);
parse_bok::function_decl export_decl(const bok::Program &prgm, const bok::Decl &decl);

parse_bok::modfile export_modfile(const bok::Project &proj);

}
